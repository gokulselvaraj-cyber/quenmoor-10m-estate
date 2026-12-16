# Nordic1Fleet Settlement

Underwriting authority limits apply to the nordic1fleet settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Underwriting team.
