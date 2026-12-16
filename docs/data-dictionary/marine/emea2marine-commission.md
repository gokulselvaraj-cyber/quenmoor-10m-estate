# Emea2Marine Commission

Every change to a emea2marine commission is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| created by | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
