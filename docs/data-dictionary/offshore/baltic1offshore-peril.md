# Baltic1Offshore Peril

The nightly batch picks up open baltic1offshore peril records and carries them into the bordereau extract.
Finance reconciles the baltic1offshore peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |

Owner: Finance team.
