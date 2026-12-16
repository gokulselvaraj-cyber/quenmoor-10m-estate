# Apac1Storage Warranty

Every change to a apac1storage warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1storage warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Underwriting team.
