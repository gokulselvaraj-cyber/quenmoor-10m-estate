# Baltic1Storage Recovery

The baltic1storage recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1storage recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Operations team.
