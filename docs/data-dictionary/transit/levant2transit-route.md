# Levant2Transit Route

Finance reconciles the levant2transit route totals against the ledger at the end of each period.
The nightly batch picks up open levant2transit route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
