# Liability Container

Finance reconciles the liability container totals against the ledger at the end of each period.
Every change to a liability container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| peril code | code | 4 |
| settlement date | date | 8 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| status code | code | 3 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
