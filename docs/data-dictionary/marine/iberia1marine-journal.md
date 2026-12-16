# Iberia1Marine Journal

The nightly batch picks up open iberia1marine journal records and carries them into the bordereau extract.
Finance reconciles the iberia1marine journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Finance team.
