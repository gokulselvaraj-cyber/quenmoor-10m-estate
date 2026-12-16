# Apac1Broker Inspection

Finance reconciles the apac1broker inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1broker inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
