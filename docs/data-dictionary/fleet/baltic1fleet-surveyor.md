# Baltic1Fleet Surveyor

Underwriting authority limits apply to the baltic1fleet surveyor; amounts above the limit go to a referral queue.
Finance reconciles the baltic1fleet surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Claims team.
