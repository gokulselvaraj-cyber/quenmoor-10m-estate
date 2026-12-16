# Amer Transit Audit

The nightly batch picks up open amer transit audit records and carries them into the bordereau extract.
Finance reconciles the amer transit audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
