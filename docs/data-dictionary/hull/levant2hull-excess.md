# Levant2Hull Excess

The nightly batch picks up open levant2hull excess records and carries them into the bordereau extract.
Finance reconciles the levant2hull excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| line count | int | 5 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Claims team.
