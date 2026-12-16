# Gulf1Broker Commission

Finance reconciles the gulf1broker commission totals against the ledger at the end of each period.
The gulf1broker commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| priority | int | 3 |
| peril code | code | 4 |
| settlement date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Reinsurance team.
