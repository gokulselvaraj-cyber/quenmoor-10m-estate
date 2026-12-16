# Amer Hull Vessel

Underwriting authority limits apply to the amer hull vessel; amounts above the limit go to a referral queue.
Finance reconciles the amer hull vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created by | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
