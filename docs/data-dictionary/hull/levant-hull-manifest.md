# Levant Hull Manifest

Underwriting authority limits apply to the levant hull manifest; amounts above the limit go to a referral queue.
Finance reconciles the levant hull manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Operations team.
