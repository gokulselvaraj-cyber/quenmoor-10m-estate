# Baltic1Cargo Depot

Underwriting authority limits apply to the baltic1cargo depot; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| insured name | str | 60 |
| contact email | str | 80 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Claims team.
