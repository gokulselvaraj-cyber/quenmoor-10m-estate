# Baltic Marine Allocation

The nightly batch picks up open baltic marine allocation records and carries them into the bordereau extract.
The baltic marine allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Finance team.
