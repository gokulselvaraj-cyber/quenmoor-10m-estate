# Emea Transit Insured

Finance reconciles the emea transit insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea transit insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Operations team.
