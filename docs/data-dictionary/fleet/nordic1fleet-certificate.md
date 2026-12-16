# Nordic1Fleet Certificate

The nightly batch picks up open nordic1fleet certificate records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Finance team.
