# Apac1Marine Invoice

Every change to a apac1marine invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1marine invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
