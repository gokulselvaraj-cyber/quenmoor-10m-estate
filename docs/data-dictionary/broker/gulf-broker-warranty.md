# Gulf Broker Warranty

Finance reconciles the gulf broker warranty totals against the ledger at the end of each period.
The gulf broker warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| quantity | int | 9 |

Owner: Underwriting team.
