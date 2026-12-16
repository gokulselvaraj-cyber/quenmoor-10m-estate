# Apac1Offshore Retrocession

Finance reconciles the apac1offshore retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1offshore retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
