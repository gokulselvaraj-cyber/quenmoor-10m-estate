# Nordic Storage Condition

The nightly batch picks up open nordic storage condition records and carries them into the bordereau extract.
Finance reconciles the nordic storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Operations team.
