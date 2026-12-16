# Levant Transit Surveyor

Finance reconciles the levant transit surveyor totals against the ledger at the end of each period.
The nightly batch picks up open levant transit surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| container count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Finance team.
