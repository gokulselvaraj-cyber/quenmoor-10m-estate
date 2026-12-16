# Baltic1Broker Ledger

Finance reconciles the baltic1broker ledger totals against the ledger at the end of each period.
The baltic1broker ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Reinsurance team.
