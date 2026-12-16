# Emea1Inland Retrocession

The nightly batch picks up open emea1inland retrocession records and carries them into the bordereau extract.
Finance reconciles the emea1inland retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Finance team.
