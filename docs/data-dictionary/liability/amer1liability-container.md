# Amer1Liability Container

Underwriting authority limits apply to the amer1liability container; amounts above the limit go to a referral queue.
Finance reconciles the amer1liability container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
