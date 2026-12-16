# Iberia1Offshore Slip

The nightly batch picks up open iberia1offshore slip records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1offshore slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Finance team.
