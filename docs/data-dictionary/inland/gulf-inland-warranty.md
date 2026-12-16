# Gulf Inland Warranty

The nightly batch picks up open gulf inland warranty records and carries them into the bordereau extract.
Finance reconciles the gulf inland warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Claims team.
