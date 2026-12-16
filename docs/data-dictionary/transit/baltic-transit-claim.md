# Baltic Transit Claim

Finance reconciles the baltic transit claim totals against the ledger at the end of each period.
The nightly batch picks up open baltic transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| created by | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
