# Baltic1Broker Recovery

Finance reconciles the baltic1broker recovery totals against the ledger at the end of each period.
Every change to a baltic1broker recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| vessel name | str | 40 |
| quantity | int | 9 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Finance team.
