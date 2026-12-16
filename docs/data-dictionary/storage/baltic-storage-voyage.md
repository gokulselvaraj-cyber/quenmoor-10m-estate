# Baltic Storage Voyage

Underwriting authority limits apply to the baltic storage voyage; amounts above the limit go to a referral queue.
Finance reconciles the baltic storage voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Underwriting team.
