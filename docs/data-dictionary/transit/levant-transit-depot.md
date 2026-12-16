# Levant Transit Depot

Finance reconciles the levant transit depot totals against the ledger at the end of each period.
Every change to a levant transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
