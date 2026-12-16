# Apac1Reinsurance Endorsement

Underwriting authority limits apply to the apac1reinsurance endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1reinsurance endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| currency code | code | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| line count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
