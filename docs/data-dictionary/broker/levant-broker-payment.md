# Levant Broker Payment

Finance reconciles the levant broker payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant broker payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Claims team.
