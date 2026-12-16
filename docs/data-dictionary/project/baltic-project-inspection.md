# Baltic Project Inspection

The nightly batch picks up open baltic project inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic project inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Claims team.
