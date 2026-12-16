# Nordic Storage Excess

Every change to a nordic storage excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic storage excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Operations team.
