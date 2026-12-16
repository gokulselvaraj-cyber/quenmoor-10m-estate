# Baltic1Project Incident

Every change to a baltic1project incident is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1project incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created by | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| country code | code | 2 |
| updated ts | ts | 26 |
| status code | code | 3 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
