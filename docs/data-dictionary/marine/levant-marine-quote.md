# Levant Marine Quote

Finance reconciles the levant marine quote totals against the ledger at the end of each period.
The nightly batch picks up open levant marine quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 10 |
| country code | code | 2 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
