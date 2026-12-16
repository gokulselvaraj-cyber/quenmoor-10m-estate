# Cargo Deductible

Underwriting authority limits apply to the cargo deductible; amounts above the limit go to a referral queue.
Finance reconciles the cargo deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| created by | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Claims team.
