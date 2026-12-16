# Gulf Offshore Cession

The nightly batch picks up open gulf offshore cession records and carries them into the bordereau extract.
Finance reconciles the gulf offshore cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Finance team.
