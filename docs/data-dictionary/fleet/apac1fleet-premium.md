# Apac1Fleet Premium

Underwriting authority limits apply to the apac1fleet premium; amounts above the limit go to a referral queue.
Finance reconciles the apac1fleet premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Claims team.
