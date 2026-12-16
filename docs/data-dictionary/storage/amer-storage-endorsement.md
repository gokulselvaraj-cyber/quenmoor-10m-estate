# Amer Storage Endorsement

Underwriting authority limits apply to the amer storage endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open amer storage endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Claims team.
