# Iberia Storage Currency

Every change to a iberia storage currency is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia storage currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| created by | str | 12 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
