# Apac1Broker Bordereau

Underwriting authority limits apply to the apac1broker bordereau; amounts above the limit go to a referral queue.
Finance reconciles the apac1broker bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Operations team.
