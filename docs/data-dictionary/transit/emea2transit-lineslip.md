# Emea2Transit Lineslip

Finance reconciles the emea2transit lineslip totals against the ledger at the end of each period.
The emea2transit lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| insured name | str | 60 |
| peril code | code | 4 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Claims team.
