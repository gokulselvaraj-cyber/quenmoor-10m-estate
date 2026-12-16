# Levant2Transit Exclusion

The levant2transit exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2transit exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
