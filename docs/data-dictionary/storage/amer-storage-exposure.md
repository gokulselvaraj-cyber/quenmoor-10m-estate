# Amer Storage Exposure

Finance reconciles the amer storage exposure totals against the ledger at the end of each period.
Every change to a amer storage exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Finance team.
