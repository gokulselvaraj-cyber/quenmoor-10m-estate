# Apac1Inland Salvage

Finance reconciles the apac1inland salvage totals against the ledger at the end of each period.
The nightly batch picks up open apac1inland salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Claims team.
