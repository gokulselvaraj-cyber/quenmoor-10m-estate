# Baltic1Offshore Premium

Finance reconciles the baltic1offshore premium totals against the ledger at the end of each period.
The nightly batch picks up open baltic1offshore premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
