# Nordic Marine Rate

Finance reconciles the nordic marine rate totals against the ledger at the end of each period.
Every change to a nordic marine rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| effective date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
