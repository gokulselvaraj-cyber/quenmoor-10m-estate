# Gulf1Fleet Deductible

Underwriting authority limits apply to the gulf1fleet deductible; amounts above the limit go to a referral queue.
The gulf1fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
