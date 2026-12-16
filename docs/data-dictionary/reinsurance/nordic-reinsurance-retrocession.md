# Nordic Reinsurance Retrocession

The nordic reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| peril code | code | 4 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Operations team.
