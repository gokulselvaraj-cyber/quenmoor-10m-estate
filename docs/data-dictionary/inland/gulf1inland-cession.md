# Gulf1Inland Cession

The nightly batch picks up open gulf1inland cession records and carries them into the bordereau extract.
Finance reconciles the gulf1inland cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Operations team.
