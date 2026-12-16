# Nordic Offshore Cancellation

Underwriting authority limits apply to the nordic offshore cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic offshore cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| insured name | str | 60 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Claims team.
