# Levant Cargo Payment

Finance reconciles the levant cargo payment totals against the ledger at the end of each period.
The nightly batch picks up open levant cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Finance team.
