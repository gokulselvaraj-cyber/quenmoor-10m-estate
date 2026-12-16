# Emea Hull Endorsement

The nightly batch picks up open emea hull endorsement records and carries them into the bordereau extract.
Finance reconciles the emea hull endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
