# Nordic1Fleet Vessel

The nightly batch picks up open nordic1fleet vessel records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
