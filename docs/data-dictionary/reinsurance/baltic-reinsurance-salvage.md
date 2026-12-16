# Baltic Reinsurance Salvage

The nightly batch picks up open baltic reinsurance salvage records and carries them into the bordereau extract.
The nightly batch picks up open baltic reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| status code | code | 3 |
| priority | int | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |

Owner: Finance team.
