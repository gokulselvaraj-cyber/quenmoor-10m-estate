# Iberia1Reinsurance Endorsement

Underwriting authority limits apply to the iberia1reinsurance endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1reinsurance endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Claims team.
