# Nordic Cargo Claim

Underwriting authority limits apply to the nordic cargo claim; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic cargo claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
