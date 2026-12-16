# Apac1Broker Excess

The nightly batch picks up open apac1broker excess records and carries them into the bordereau extract.
Finance reconciles the apac1broker excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Finance team.
