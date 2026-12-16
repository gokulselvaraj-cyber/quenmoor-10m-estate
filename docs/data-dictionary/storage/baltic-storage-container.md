# Baltic Storage Container

Underwriting authority limits apply to the baltic storage container; amounts above the limit go to a referral queue.
Finance reconciles the baltic storage container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
