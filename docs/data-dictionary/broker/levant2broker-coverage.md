# Levant2Broker Coverage

Finance reconciles the levant2broker coverage totals against the ledger at the end of each period.
Every change to a levant2broker coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Underwriting team.
