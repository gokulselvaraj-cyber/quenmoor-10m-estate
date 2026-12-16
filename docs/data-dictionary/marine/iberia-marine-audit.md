# Iberia Marine Audit

The iberia marine audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |

Owner: Underwriting team.
