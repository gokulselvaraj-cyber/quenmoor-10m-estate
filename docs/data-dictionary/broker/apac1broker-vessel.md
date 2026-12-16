# Apac1Broker Vessel

Finance reconciles the apac1broker vessel totals against the ledger at the end of each period.
The nightly batch picks up open apac1broker vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
