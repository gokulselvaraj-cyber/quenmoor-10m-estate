# Iberia1Reinsurance Carrier

The nightly batch picks up open iberia1reinsurance carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1reinsurance carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| container count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Underwriting team.
