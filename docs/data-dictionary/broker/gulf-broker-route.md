# Gulf Broker Route

Finance reconciles the gulf broker route totals against the ledger at the end of each period.
The nightly batch picks up open gulf broker route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
