# Emea1Liability Port

Underwriting authority limits apply to the emea1liability port; amounts above the limit go to a referral queue.
Finance reconciles the emea1liability port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Claims team.
