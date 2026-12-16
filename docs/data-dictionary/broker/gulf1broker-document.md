# Gulf1Broker Document

Underwriting authority limits apply to the gulf1broker document; amounts above the limit go to a referral queue.
Finance reconciles the gulf1broker document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Finance team.
