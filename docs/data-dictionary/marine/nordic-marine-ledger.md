# Nordic Marine Ledger

Finance reconciles the nordic marine ledger totals against the ledger at the end of each period.
The nordic marine ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
