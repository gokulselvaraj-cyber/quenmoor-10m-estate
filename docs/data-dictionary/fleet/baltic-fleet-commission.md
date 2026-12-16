# Baltic Fleet Commission

The nightly batch picks up open baltic fleet commission records and carries them into the bordereau extract.
The baltic fleet commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Claims team.
