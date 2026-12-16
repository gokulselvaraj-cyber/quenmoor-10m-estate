# Baltic Transit Slip

Underwriting authority limits apply to the baltic transit slip; amounts above the limit go to a referral queue.
The baltic transit slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Operations team.
