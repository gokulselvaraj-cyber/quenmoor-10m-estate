# Iberia Transit Currency

Underwriting authority limits apply to the iberia transit currency; amounts above the limit go to a referral queue.
Finance reconciles the iberia transit currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
