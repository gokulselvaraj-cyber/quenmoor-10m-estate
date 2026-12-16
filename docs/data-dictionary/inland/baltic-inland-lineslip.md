# Baltic Inland Lineslip

Finance reconciles the baltic inland lineslip totals against the ledger at the end of each period.
The nightly batch picks up open baltic inland lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Operations team.
