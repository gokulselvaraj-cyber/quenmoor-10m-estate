# Levant2Offshore Salvage

Finance reconciles the levant2offshore salvage totals against the ledger at the end of each period.
The nightly batch picks up open levant2offshore salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
