# Gulf1Storage Depot

Underwriting authority limits apply to the gulf1storage depot; amounts above the limit go to a referral queue.
Finance reconciles the gulf1storage depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Finance team.
