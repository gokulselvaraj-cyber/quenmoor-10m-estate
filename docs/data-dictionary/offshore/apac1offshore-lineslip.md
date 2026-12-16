# Apac1Offshore Lineslip

Finance reconciles the apac1offshore lineslip totals against the ledger at the end of each period.
The apac1offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
