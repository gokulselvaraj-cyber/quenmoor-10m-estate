# Levant2Hull Peril

Finance reconciles the levant2hull peril totals against the ledger at the end of each period.
The nightly batch picks up open levant2hull peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Finance team.
