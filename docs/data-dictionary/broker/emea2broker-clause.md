# Emea2Broker Clause

Every change to a emea2broker clause is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2broker clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Finance team.
