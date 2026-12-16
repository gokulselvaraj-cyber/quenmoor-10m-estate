# Levant2Broker Payment

Finance reconciles the levant2broker payment totals against the ledger at the end of each period.
The nightly batch picks up open levant2broker payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
