# Levant Inland Document

The nightly batch picks up open levant inland document records and carries them into the bordereau extract.
Finance reconciles the levant inland document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Operations team.
