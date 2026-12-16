# Emea1Hull Claim

The emea1hull claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1hull claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
