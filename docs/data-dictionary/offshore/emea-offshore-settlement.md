# Emea Offshore Settlement

Finance reconciles the emea offshore settlement totals against the ledger at the end of each period.
The nightly batch picks up open emea offshore settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 10 |
| container count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
