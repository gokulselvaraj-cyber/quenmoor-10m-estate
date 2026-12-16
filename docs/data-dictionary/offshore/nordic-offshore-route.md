# Nordic Offshore Route

Finance reconciles the nordic offshore route totals against the ledger at the end of each period.
Every change to a nordic offshore route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
