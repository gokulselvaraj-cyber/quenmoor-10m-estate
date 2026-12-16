# Levant Offshore Commission

Finance reconciles the levant offshore commission totals against the ledger at the end of each period.
The levant offshore commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
