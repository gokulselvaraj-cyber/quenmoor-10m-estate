# Levant2Marine Statement

Finance reconciles the levant2marine statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2marine statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Reinsurance team.
