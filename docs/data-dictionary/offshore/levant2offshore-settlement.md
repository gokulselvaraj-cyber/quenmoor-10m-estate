# Levant2Offshore Settlement

Finance reconciles the levant2offshore settlement totals against the ledger at the end of each period.
Every change to a levant2offshore settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
