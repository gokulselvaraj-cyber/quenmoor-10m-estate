# Apac Marine Clause

Underwriting authority limits apply to the apac marine clause; amounts above the limit go to a referral queue.
Every change to a apac marine clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Claims team.
