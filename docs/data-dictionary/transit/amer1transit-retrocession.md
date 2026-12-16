# Amer1Transit Retrocession

The nightly batch picks up open amer1transit retrocession records and carries them into the bordereau extract.
Finance reconciles the amer1transit retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Finance team.
