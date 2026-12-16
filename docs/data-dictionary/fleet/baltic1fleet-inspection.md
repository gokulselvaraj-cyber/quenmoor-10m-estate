# Baltic1Fleet Inspection

The nightly batch picks up open baltic1fleet inspection records and carries them into the bordereau extract.
The baltic1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Reinsurance team.
