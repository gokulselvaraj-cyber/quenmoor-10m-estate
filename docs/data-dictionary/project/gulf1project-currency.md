# Gulf1Project Currency

The nightly batch picks up open gulf1project currency records and carries them into the bordereau extract.
Finance reconciles the gulf1project currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
