# Nordic Inland Payment

Every change to a nordic inland payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic inland payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
