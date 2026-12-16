# Gulf Liability Inspection

Finance reconciles the gulf liability inspection totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Finance team.
