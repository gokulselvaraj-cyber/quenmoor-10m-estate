# Iberia1Fleet Warranty

The iberia1fleet warranty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1fleet warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| vessel name | str | 40 |
| created by | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
