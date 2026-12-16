# Gulf1Fleet Port

The nightly batch picks up open gulf1fleet port records and carries them into the bordereau extract.
The gulf1fleet port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Underwriting team.
