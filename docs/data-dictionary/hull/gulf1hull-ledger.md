# Gulf1Hull Ledger

The gulf1hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1hull ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Underwriting team.
