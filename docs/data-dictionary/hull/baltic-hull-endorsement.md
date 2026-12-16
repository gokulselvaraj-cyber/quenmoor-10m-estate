# Baltic Hull Endorsement

Finance reconciles the baltic hull endorsement totals against the ledger at the end of each period.
Every change to a baltic hull endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Claims team.
