# Gulf Marine Payment

The nightly batch picks up open gulf marine payment records and carries them into the bordereau extract.
Finance reconciles the gulf marine payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| peril code | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Claims team.
