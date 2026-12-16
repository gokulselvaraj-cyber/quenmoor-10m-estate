# Baltic Hull Slip

Finance reconciles the baltic hull slip totals against the ledger at the end of each period.
The nightly batch picks up open baltic hull slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
