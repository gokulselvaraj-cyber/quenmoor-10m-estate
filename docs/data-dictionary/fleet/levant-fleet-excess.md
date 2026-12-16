# Levant Fleet Excess

Finance reconciles the levant fleet excess totals against the ledger at the end of each period.
The levant fleet excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| contact email | str | 80 |
| peril code | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Underwriting team.
