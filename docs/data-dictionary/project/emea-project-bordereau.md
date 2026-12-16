# Emea Project Bordereau

Underwriting authority limits apply to the emea project bordereau; amounts above the limit go to a referral queue.
Finance reconciles the emea project bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
