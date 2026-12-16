# Gulf1Hull Instalment

Finance reconciles the gulf1hull instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1hull instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| settlement date | date | 8 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
