# Emea Transit Voyage

Finance reconciles the emea transit voyage totals against the ledger at the end of each period.
The nightly batch picks up open emea transit voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
