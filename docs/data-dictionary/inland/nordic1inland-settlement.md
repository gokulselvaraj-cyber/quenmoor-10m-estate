# Nordic1Inland Settlement

The nightly batch picks up open nordic1inland settlement records and carries them into the bordereau extract.
The nordic1inland settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| line count | int | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Claims team.
