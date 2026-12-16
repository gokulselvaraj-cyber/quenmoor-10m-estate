# Nordic Project Exclusion

Finance reconciles the nordic project exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Underwriting team.
