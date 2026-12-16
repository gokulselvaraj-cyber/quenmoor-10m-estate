# Apac Marine Currency

Every change to a apac marine currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac marine currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
