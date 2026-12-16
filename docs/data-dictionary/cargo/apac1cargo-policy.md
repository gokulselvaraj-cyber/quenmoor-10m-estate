# Apac1Cargo Policy

Finance reconciles the apac1cargo policy totals against the ledger at the end of each period.
The nightly batch picks up open apac1cargo policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
