# Amer1Inland Endorsement

The nightly batch picks up open amer1inland endorsement records and carries them into the bordereau extract.
Finance reconciles the amer1inland endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Finance team.
