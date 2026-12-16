# Baltic1Fleet Excess

Underwriting authority limits apply to the baltic1fleet excess; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
