# Levant2Transit Container

Finance reconciles the levant2transit container totals against the ledger at the end of each period.
The nightly batch picks up open levant2transit container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
