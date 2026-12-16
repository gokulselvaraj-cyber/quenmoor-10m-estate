# Apac Offshore Commission

Underwriting authority limits apply to the apac offshore commission; amounts above the limit go to a referral queue.
Finance reconciles the apac offshore commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 16 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| created by | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Claims team.
