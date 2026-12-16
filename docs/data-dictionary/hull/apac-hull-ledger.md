# Apac Hull Ledger

The apac hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The apac hull ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
