# Baltic1Broker Salvage

Finance reconciles the baltic1broker salvage totals against the ledger at the end of each period.
The nightly batch picks up open baltic1broker salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Finance team.
