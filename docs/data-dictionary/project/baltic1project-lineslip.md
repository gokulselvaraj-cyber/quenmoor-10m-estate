# Baltic1Project Lineslip

Finance reconciles the baltic1project lineslip totals against the ledger at the end of each period.
Every change to a baltic1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Finance team.
