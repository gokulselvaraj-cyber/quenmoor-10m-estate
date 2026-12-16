# Levant2Marine Coverage

The nightly batch picks up open levant2marine coverage records and carries them into the bordereau extract.
Finance reconciles the levant2marine coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| vessel name | str | 40 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
