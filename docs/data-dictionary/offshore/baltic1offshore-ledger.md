# Baltic1Offshore Ledger

The nightly batch picks up open baltic1offshore ledger records and carries them into the bordereau extract.
The baltic1offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
