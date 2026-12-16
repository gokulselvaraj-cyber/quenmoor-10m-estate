# Gulf Hull Adjuster

Finance reconciles the gulf hull adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf hull adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
