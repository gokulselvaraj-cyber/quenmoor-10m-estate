# Emea Fleet Quote

Finance reconciles the emea fleet quote totals against the ledger at the end of each period.
The nightly batch picks up open emea fleet quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
