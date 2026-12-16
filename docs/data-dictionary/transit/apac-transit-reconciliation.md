# Apac Transit Reconciliation

Underwriting authority limits apply to the apac transit reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the apac transit reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Claims team.
