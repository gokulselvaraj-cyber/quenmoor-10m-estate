# Levant Project Payment

Finance reconciles the levant project payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant project payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| created ts | ts | 26 |
| quantity | int | 9 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| status code | code | 3 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
