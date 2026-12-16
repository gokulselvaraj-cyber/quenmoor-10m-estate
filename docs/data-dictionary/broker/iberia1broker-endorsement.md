# Iberia1Broker Endorsement

The nightly batch picks up open iberia1broker endorsement records and carries them into the bordereau extract.
Finance reconciles the iberia1broker endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Underwriting team.
