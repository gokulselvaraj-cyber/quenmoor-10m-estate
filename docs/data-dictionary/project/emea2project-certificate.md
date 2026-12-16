# Emea2Project Certificate

Finance reconciles the emea2project certificate totals against the ledger at the end of each period.
The emea2project certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| line count | int | 5 |
| status code | code | 3 |
| peril code | code | 4 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Operations team.
