# Nordic Fleet Journal

The nightly batch picks up open nordic fleet journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic fleet journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Finance team.
