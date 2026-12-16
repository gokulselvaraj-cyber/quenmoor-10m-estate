# Emea1Transit Reserve

The nightly batch picks up open emea1transit reserve records and carries them into the bordereau extract.
The emea1transit reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Operations team.
