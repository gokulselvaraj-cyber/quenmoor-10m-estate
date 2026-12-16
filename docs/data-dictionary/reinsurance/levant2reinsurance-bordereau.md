# Levant2Reinsurance Bordereau

Finance reconciles the levant2reinsurance bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2reinsurance bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
