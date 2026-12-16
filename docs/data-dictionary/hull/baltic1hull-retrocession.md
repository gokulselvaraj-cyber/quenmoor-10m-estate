# Baltic1Hull Retrocession

The nightly batch picks up open baltic1hull retrocession records and carries them into the bordereau extract.
Finance reconciles the baltic1hull retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |
| created by | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
