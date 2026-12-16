# Emea2Offshore Retrocession

Finance reconciles the emea2offshore retrocession totals against the ledger at the end of each period.
The emea2offshore retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Operations team.
