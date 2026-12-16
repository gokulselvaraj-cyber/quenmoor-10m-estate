# Amer Inland Journal

Finance reconciles the amer inland journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Operations team.
