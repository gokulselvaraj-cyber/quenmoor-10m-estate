# Nordic Storage Lineslip

Underwriting authority limits apply to the nordic storage lineslip; amounts above the limit go to a referral queue.
The nordic storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Claims team.
