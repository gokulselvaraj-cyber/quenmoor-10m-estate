# Levant Broker Exposure

The levant broker exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant broker exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
