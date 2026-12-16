# Apac Hull Treaty

Finance reconciles the apac hull treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac hull treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
