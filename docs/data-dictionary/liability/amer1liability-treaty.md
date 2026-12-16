# Amer1Liability Treaty

Underwriting authority limits apply to the amer1liability treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1liability treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
