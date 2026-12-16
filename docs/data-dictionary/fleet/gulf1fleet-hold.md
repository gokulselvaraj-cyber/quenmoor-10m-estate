# Gulf1Fleet Hold

The nightly batch picks up open gulf1fleet hold records and carries them into the bordereau extract.
Finance reconciles the gulf1fleet hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
