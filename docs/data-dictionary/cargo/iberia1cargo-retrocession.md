# Iberia1Cargo Retrocession

Every change to a iberia1cargo retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1cargo retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| country code | code | 2 |
| status code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Finance team.
