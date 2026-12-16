# Iberia Fleet Exposure

The nightly batch picks up open iberia fleet exposure records and carries them into the bordereau extract.
Finance reconciles the iberia fleet exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
