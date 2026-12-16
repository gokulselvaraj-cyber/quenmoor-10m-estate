# Gulf1Inland Statement

The gulf1inland statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.
