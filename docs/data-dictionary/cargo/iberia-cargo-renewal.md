# Iberia Cargo Renewal

Finance reconciles the iberia cargo renewal totals against the ledger at the end of each period.
Every change to a iberia cargo renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| net amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Underwriting team.
