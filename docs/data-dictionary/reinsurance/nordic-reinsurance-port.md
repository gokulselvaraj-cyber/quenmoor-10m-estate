# Nordic Reinsurance Port

The nightly batch picks up open nordic reinsurance port records and carries them into the bordereau extract.
Finance reconciles the nordic reinsurance port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Operations team.
