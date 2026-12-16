# Iberia Offshore Ledger

Finance reconciles the iberia offshore ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia offshore ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Operations team.
