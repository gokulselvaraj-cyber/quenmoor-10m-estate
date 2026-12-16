# Levant Marine Document

Finance reconciles the levant marine document totals against the ledger at the end of each period.
Every change to a levant marine document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| created ts | ts | 26 |
| currency code | code | 3 |
| country code | code | 2 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
