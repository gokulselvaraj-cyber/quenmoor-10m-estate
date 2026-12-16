# Gulf1Transit Tariff

The nightly batch picks up open gulf1transit tariff records and carries them into the bordereau extract.
Finance reconciles the gulf1transit tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Finance team.
