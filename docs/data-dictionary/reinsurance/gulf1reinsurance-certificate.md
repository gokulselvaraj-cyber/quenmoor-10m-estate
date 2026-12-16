# Gulf1Reinsurance Certificate

Finance reconciles the gulf1reinsurance certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1reinsurance certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Operations team.
