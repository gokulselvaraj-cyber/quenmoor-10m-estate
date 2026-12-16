# Iberia Cargo Exclusion

The nightly batch picks up open iberia cargo exclusion records and carries them into the bordereau extract.
Finance reconciles the iberia cargo exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| cargo class | code | 4 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Underwriting team.
