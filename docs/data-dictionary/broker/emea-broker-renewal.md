# Emea Broker Renewal

Every change to a emea broker renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the emea broker renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Claims team.
