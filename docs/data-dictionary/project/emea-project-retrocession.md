# Emea Project Retrocession

Finance reconciles the emea project retrocession totals against the ledger at the end of each period.
The nightly batch picks up open emea project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| status code | code | 3 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
