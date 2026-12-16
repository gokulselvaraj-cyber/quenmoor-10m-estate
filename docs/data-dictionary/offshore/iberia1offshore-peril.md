# Iberia1Offshore Peril

The nightly batch picks up open iberia1offshore peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1offshore peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Claims team.
