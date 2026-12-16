# Apac Transit Insured

Finance reconciles the apac transit insured totals against the ledger at the end of each period.
The nightly batch picks up open apac transit insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Finance team.
