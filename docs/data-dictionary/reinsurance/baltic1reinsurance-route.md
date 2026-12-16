# Baltic1Reinsurance Route

Underwriting authority limits apply to the baltic1reinsurance route; amounts above the limit go to a referral queue.
Finance reconciles the baltic1reinsurance route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| country code | code | 2 |
| currency code | code | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Operations team.
