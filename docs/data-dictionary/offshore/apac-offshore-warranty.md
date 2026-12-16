# Apac Offshore Warranty

Finance reconciles the apac offshore warranty totals against the ledger at the end of each period.
Every change to a apac offshore warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Claims team.
