# Baltic Broker Reserve

Underwriting authority limits apply to the baltic broker reserve; amounts above the limit go to a referral queue.
The baltic broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| country code | code | 2 |
| vessel name | str | 40 |
| port of loading | str | 5 |

Owner: Reinsurance team.
