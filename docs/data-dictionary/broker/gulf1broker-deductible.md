# Gulf1Broker Deductible

The nightly batch picks up open gulf1broker deductible records and carries them into the bordereau extract.
Finance reconciles the gulf1broker deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Finance team.
