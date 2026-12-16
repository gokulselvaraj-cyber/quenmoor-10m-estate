# Broker Carrier

The broker carrier is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the broker carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
