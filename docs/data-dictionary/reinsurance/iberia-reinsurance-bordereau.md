# Iberia Reinsurance Bordereau

Underwriting authority limits apply to the iberia reinsurance bordereau; amounts above the limit go to a referral queue.
The iberia reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
