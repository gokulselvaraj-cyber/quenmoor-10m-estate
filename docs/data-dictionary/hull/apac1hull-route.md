# Apac1Hull Route

Every change to a apac1hull route is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1hull route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| quantity | int | 9 |
| status code | code | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
