# Emea Marine Clause

Underwriting authority limits apply to the emea marine clause; amounts above the limit go to a referral queue.
Finance reconciles the emea marine clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Underwriting team.
