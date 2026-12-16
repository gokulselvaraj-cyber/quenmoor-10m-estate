# Reinsurance Voyage

The reinsurance voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the reinsurance voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Claims team.
