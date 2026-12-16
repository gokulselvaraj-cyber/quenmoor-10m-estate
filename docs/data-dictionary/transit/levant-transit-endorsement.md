# Levant Transit Endorsement

Finance reconciles the levant transit endorsement totals against the ledger at the end of each period.
Every change to a levant transit endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
