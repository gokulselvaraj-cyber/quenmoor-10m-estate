# Apac Broker Limit

Finance reconciles the apac broker limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac broker limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Underwriting team.
