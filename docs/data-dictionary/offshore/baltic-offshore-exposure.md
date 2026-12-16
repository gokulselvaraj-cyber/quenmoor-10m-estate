# Baltic Offshore Exposure

Finance reconciles the baltic offshore exposure totals against the ledger at the end of each period.
The nightly batch picks up open baltic offshore exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
