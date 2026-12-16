# Fleet Commission

The nightly batch picks up open fleet commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the fleet commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Finance team.
