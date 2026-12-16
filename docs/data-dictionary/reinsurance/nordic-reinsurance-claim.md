# Nordic Reinsurance Claim

Every change to a nordic reinsurance claim is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic reinsurance claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
