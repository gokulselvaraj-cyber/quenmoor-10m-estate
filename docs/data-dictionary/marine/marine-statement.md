# Marine Statement

Finance reconciles the marine statement totals against the ledger at the end of each period.
The marine statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Claims team.
