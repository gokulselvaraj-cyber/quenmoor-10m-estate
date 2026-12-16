# Emea1Cargo Port

Finance reconciles the emea1cargo port totals against the ledger at the end of each period.
The nightly batch picks up open emea1cargo port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
