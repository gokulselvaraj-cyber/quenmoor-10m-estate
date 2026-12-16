# Gulf Offshore Accumulation

Finance reconciles the gulf offshore accumulation totals against the ledger at the end of each period.
The gulf offshore accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Claims team.
