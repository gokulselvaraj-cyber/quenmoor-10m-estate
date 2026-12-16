# Nordic Transit Exposure

Finance reconciles the nordic transit exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic transit exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| settlement date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
