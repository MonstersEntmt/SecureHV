// AUTO-GENERATED with x86cpuid
// Do not modify

#pragma once

#include <stdint.h>

#define __cpuid(__leaf, __eax, __ebx, __ecx, __edx)            \
	__asm("  xchg{q|}  {:%%|}rbx,%q1\n"                         \
		  "  cpuid\n"                                          \
		  "  xchg{q|}  {:%%|}rbx,%q1"                           \
		  : "=a"(__eax), "=r"(__ebx), "=c"(__ecx), "=d"(__edx) \
		  : "0"(__leaf))

#define __cpuid_count(__leaf, __count, __eax, __ebx, __ecx, __edx) \
	__asm("  xchg{q|}  {:%%|}rbx,%q1\n"                             \
		  "  cpuid\n"                                              \
		  "  xchg{q|}  {:%%|}rbx,%q1"                               \
		  : "=a"(__eax), "=r"(__ebx), "=c"(__ecx), "=d"(__edx)     \
		  : "0"(__leaf), "2"(__count))

{% macro structField field %}
	uint32_t {{ field.name }} : {{ field.bits }};{% if len(field.desc) > 0 %} // {{ field.desc }}{% endif %}
{% endmacro %}
{% macro structFields fieldName, fieldDesc, fields %}
// {{ fieldName }}{% if len(fieldDesc) > 0 %} {{ fieldDesc }}{% endif %}
	{% for field in fields %}
		{{ structField(field) }}
	{% endfor %}
{% endmacro %}
{% macro fieldEnums structName, fields %}
	{% for field in fields %}
		{% if len(field.values) > 0 %}

enum {{ structName }}_{{ field.name }}
{
			{% for value in field.values %}
	{{ structName }}_{{ field.name }}_{{ value.name }} = {{ value.id }},{% if len(value.desc) > 0 %} // {{ value.desc }}{% endif %}
			{% endfor %}
};
		{% endif %}
	{% endfor %}
{% endmacro %}

{% for leaf in leafs %}
	{% var barlen = max(len(leaf.name), max(len(line) for line in leaf.desc.splitlines())) %}
//-{{ '-' * barlen }}
//+CPUID 0x{{ f"{leaf.id:08X}" }} {{ leaf.name }}
	{% for line in leaf.desc.splitlines() %}
// {{ line }}
	{% endfor %}
//-{{ '-' * barlen }}

	{% for subleaf in leaf.subleafs %}
		{% if subleaf.lastID != subleaf.id %}
// Subleaf 0x{{ f"{subleaf.id:02X}" }} to 0x{{ f"{subleaf.lastID:02X}" }} {{ subleaf.name }}
		{% else %}
// Subleaf 0x{{ f"{subleaf.id:02X}" }} {{ subleaf.name }}
		{% endif %}
		{% for line in subleaf.desc.splitlines() %}
// {{ line }}
		{% endfor %}
		{% var structName = f"CPUID_0x{leaf.id:08X}_0x{subleaf.id:02X}_0x{subleaf.lastID:02X}" if subleaf.lastID != subleaf.id else f"CPUID_0x{leaf.id:08X}_0x{subleaf.id:02X}" %}
struct {{ structName }}
{
		{{ structFields("eax", subleaf.eax.desc, subleaf.eax.fields) }}
		{{ structFields("ebx", subleaf.ebx.desc, subleaf.ebx.fields) }}
		{{ structFields("ecx", subleaf.ecx.desc, subleaf.ecx.fields) }}
		{{ structFields("edx", subleaf.edx.desc, subleaf.edx.fields) }}
};
		{{ fieldEnums(structName, subleaf.eax.fields) }}
		{{ fieldEnums(structName, subleaf.ebx.fields) }}
		{{ fieldEnums(structName, subleaf.ecx.fields) }}
		{{ fieldEnums(structName, subleaf.edx.fields) }}
	{% endfor %}

//-{{ '-' * barlen }}
//-CPUID 0x{{ f"{leaf.id:08X}" }} {{ leaf.name }}
//-{{ '-' * barlen }}

{% endfor %}
struct CPUIDS
{
{% for leaf in leafs %}
	{% for subleaf in leaf.subleafs %}
		{% var structName = f"CPUID_0x{leaf.id:08X}_0x{subleaf.id:02X}_0x{subleaf.lastID:02X}" if subleaf.lastID != subleaf.id else f"CPUID_0x{leaf.id:08X}_0x{subleaf.id:02X}" %}
	struct {{ structName }} {{ structName }}{% if subleaf.lastID != subleaf.id %}[{{ 1 + subleaf.lastID - subleaf.id }}]{% endif %};
	{% endfor %}
{% endfor %}
};