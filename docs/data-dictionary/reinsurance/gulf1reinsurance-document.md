# Gulf1Reinsurance Document

The gulf1reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1reinsurance document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Reinsurance team.
