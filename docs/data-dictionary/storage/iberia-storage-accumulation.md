# Iberia Storage Accumulation

Every change to a iberia storage accumulation is written to the audit table with the user id and a timestamp.
Every change to a iberia storage accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
