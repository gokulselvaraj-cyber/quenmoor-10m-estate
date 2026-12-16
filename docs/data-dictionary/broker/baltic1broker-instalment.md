# Baltic1Broker Instalment

Finance reconciles the baltic1broker instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1broker instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| status code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
