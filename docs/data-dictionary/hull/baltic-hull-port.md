# Baltic Hull Port

The baltic hull port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic hull port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Reinsurance team.
