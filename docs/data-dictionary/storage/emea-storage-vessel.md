# Emea Storage Vessel

Underwriting authority limits apply to the emea storage vessel; amounts above the limit go to a referral queue.
Every change to a emea storage vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |
| status code | code | 3 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
