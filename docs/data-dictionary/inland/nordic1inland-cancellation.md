# Nordic1Inland Cancellation

The nightly batch picks up open nordic1inland cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1inland cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
