# Amer Marine Deductible

Underwriting authority limits apply to the amer marine deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open amer marine deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Operations team.
