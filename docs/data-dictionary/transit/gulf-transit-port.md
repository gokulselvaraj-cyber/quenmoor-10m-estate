# Gulf Transit Port

Underwriting authority limits apply to the gulf transit port; amounts above the limit go to a referral queue.
The gulf transit port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| vessel name | str | 40 |
| line count | int | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Claims team.
