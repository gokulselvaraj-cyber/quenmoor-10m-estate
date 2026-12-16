# Nordic Marine Manifest

Finance reconciles the nordic marine manifest totals against the ledger at the end of each period.
Every change to a nordic marine manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Underwriting team.
