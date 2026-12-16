# Apac1Offshore Clause

Every change to a apac1offshore clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1offshore clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Underwriting team.
