# Levant2Offshore Document

The nightly batch picks up open levant2offshore document records and carries them into the bordereau extract.
Finance reconciles the levant2offshore document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Claims team.
