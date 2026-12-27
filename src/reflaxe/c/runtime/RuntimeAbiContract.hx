package reflaxe.c.runtime;

import haxe.crypto.Sha256;
import haxe.io.Bytes;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeAbiCompatibility;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeAbiContractRecord;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeAbiStability;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeApplicationAbiStatus;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeFeatureDefinition;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimeGeneratedAbiCheck;
import reflaxe.c.runtime.RuntimeFeatureModel.RuntimePublicExportTypePolicy;

/** One internal runtime compatibility contract shared by headers, manifests, and generated C. */
class RuntimeAbiContract {
	public static inline final MAJOR = 0;
	public static inline final MINOR = 20;
	public static inline final PATCH = 0;
	public static inline final MAJOR_MACRO = "HXC_RUNTIME_ABI_MAJOR";
	public static inline final MAJOR_CHECK_TYPE = "hxc_runtime_abi_major_must_match";
	public static inline final SOURCE_HASH_ALGORITHM = "sha256";
	public static inline final RUNTIME_C_STANDARD = "c11";
	public static inline final PUBLIC_HEADER_CPP_STANDARD = "c++17";

	static final FORBIDDEN_APPLICATION_EXPORT_TYPES = [
		"hxc_allocation",
		"hxc_allocator",
		"hxc_array",
		"hxc_array_element_ops",
		"hxc_array_ref",
		"hxc_borrowed_cstring",
		"hxc_byte_view",
		"hxc_bytes_ref",
		"hxc_call_cstring",
		"hxc_condition",
		"hxc_dynamic_type",
		"hxc_exception_cleanup",
		"hxc_exception_frame",
		"hxc_gc",
		"hxc_gc_allocation",
		"hxc_gc_config",
		"hxc_gc_exact_index_entry",
		"hxc_gc_pin",
		"hxc_gc_root_frame",
		"hxc_gc_root_table",
		"hxc_gc_stats",
		"hxc_gc_thread",
		"hxc_gc_thread_coordinator",
		"hxc_gc_thread_token",
		"hxc_int_bool_map_ref",
		"hxc_iterator_element_ops",
		"hxc_iterator_ref",
		"hxc_iterator_root_ops",
		"hxc_mutex",
		"hxc_object_header",
		"hxc_owned_cstring",
		"hxc_owned_string",
		"hxc_semaphore",
		"hxc_string",
		"hxc_string_buffer",
		"hxc_string_map_ref",
		"hxc_string_map_value_ops",
		"hxc_tls_key",
		"hxc_type_descriptor",
		"hxc_typed_map_key_ops",
		"hxc_typed_map_ref",
		"hxc_typed_map_value_ops",
		"hxc_utf8_step",
		"hxc_value"
	];

	public static function snapshot(definitions:Array<RuntimeFeatureDefinition>):RuntimeAbiContractRecord {
		return {
			stability: RuntimeAbiStability.InternalVersioned,
			version: {major: MAJOR, minor: MINOR, patch: PATCH},
			generatedCodeCompatibility: RuntimeAbiCompatibility.SameMajor,
			generatedCodeCheck: RuntimeGeneratedAbiCheck.C11StaticAssert,
			runtimeMajorMacro: MAJOR_MACRO,
			publicBoundary: {
				applicationAbiStatus: RuntimeApplicationAbiStatus.Unsupported,
				exportTypePolicy: RuntimePublicExportTypePolicy.RuntimeStructsForbidden,
				forbiddenRuntimeTypes: FORBIDDEN_APPLICATION_EXPORT_TYPES.copy()
			},
			releaseProvenance: {
				sourceHashAlgorithm: SOURCE_HASH_ALGORITHM,
				sourceSetSha256: sourceSetSha256(definitions),
				runtimeCStandard: RUNTIME_C_STANDARD,
				publicHeaderCppStandard: PUBLIC_HEADER_CPP_STANDARD
			}
		};
	}

	static function sourceSetSha256(definitions:Array<RuntimeFeatureDefinition>):String {
		final entries:Array<String> = [];
		for (definition in definitions) {
			for (artifact in definition.artifacts) {
				entries.push("" + artifact.sourcePath + "\x00" + artifact.sourceSha256 + "\n");
			}
		}
		entries.sort(compareUtf8);
		return Sha256.make(Bytes.ofString(entries.join(""))).toHex();
	}

	static function compareUtf8(left:String, right:String):Int {
		return reflaxe.c.CUtf8Order.compare(left, right);
	}
}
