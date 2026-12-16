# Gulf Transit Ledger

The nightly batch picks up open gulf transit ledger records and carries them into the bordereau extract.
Finance reconciles the gulf transit ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
