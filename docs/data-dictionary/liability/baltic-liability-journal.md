# Baltic Liability Journal

Finance reconciles the baltic liability journal totals against the ledger at the end of each period.
The baltic liability journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
