# Amer1Offshore Port

Underwriting authority limits apply to the amer1offshore port; amounts above the limit go to a referral queue.
The amer1offshore port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
