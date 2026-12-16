# Amer Offshore Clause

Underwriting authority limits apply to the amer offshore clause; amounts above the limit go to a referral queue.
Finance reconciles the amer offshore clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Claims team.
