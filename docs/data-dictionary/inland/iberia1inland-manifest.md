# Iberia1Inland Manifest

Finance reconciles the iberia1inland manifest totals against the ledger at the end of each period.
The nightly batch picks up open iberia1inland manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
