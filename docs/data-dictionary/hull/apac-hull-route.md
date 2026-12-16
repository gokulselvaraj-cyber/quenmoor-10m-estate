# Apac Hull Route

The nightly batch picks up open apac hull route records and carries them into the bordereau extract.
Finance reconciles the apac hull route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Finance team.
