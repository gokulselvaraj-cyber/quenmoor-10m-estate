# Amer Hull Currency

The nightly batch picks up open amer hull currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| quantity | int | 9 |
| insured name | str | 60 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
