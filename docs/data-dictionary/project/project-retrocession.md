# Project Retrocession

The project retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the project retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Operations team.
