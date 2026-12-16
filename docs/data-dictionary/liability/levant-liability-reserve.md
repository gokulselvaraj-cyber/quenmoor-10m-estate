# Levant Liability Reserve

Every change to a levant liability reserve is written to the audit table with the user id and a timestamp.
Every change to a levant liability reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Reinsurance team.
