# Amer1Offshore Currency

The nightly batch picks up open amer1offshore currency records and carries them into the bordereau extract.
Finance reconciles the amer1offshore currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Operations team.
