# Gulf Reinsurance Rate

Finance reconciles the gulf reinsurance rate totals against the ledger at the end of each period.
The gulf reinsurance rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
