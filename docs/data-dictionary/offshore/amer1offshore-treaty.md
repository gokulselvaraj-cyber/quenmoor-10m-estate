# Amer1Offshore Treaty

Underwriting authority limits apply to the amer1offshore treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1offshore treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| status code | code | 3 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Underwriting team.
