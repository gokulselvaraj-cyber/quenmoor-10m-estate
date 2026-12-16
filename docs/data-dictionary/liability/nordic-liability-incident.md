# Nordic Liability Incident

Finance reconciles the nordic liability incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic liability incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
