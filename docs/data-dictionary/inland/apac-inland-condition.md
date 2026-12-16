# Apac Inland Condition

The apac inland condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac inland condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| line count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Reinsurance team.
