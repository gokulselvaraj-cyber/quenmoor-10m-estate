# Baltic Offshore Adjuster

Finance reconciles the baltic offshore adjuster totals against the ledger at the end of each period.
The baltic offshore adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Reinsurance team.
