# Levant Reinsurance Claim

Underwriting authority limits apply to the levant reinsurance claim; amounts above the limit go to a referral queue.
Finance reconciles the levant reinsurance claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Underwriting team.
