# Amer1Liability Document

The nightly batch picks up open amer1liability document records and carries them into the bordereau extract.
Finance reconciles the amer1liability document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
