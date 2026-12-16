# Nordic1Inland Depot

Underwriting authority limits apply to the nordic1inland depot; amounts above the limit go to a referral queue.
Every change to a nordic1inland depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Underwriting team.
