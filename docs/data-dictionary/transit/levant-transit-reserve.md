# Levant Transit Reserve

The nightly batch picks up open levant transit reserve records and carries them into the bordereau extract.
The nightly batch picks up open levant transit reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| priority | int | 3 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Finance team.
