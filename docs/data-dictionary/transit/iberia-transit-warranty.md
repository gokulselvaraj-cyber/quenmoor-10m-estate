# Iberia Transit Warranty

Finance reconciles the iberia transit warranty totals against the ledger at the end of each period.
Every change to a iberia transit warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Claims team.
