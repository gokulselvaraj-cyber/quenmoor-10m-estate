# Emea Transit Peril

The nightly batch picks up open emea transit peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea transit peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| priority | int | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |

Owner: Operations team.
