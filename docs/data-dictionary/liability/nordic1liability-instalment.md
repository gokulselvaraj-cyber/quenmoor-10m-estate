# Nordic1Liability Instalment

Underwriting authority limits apply to the nordic1liability instalment; amounts above the limit go to a referral queue.
Every change to a nordic1liability instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Operations team.
