# Levant Storage Quote

The levant storage quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant storage quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
