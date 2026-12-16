# Baltic1Inland Invoice

The nightly batch picks up open baltic1inland invoice records and carries them into the bordereau extract.
Finance reconciles the baltic1inland invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Claims team.
