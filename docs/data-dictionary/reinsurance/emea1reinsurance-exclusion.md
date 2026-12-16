# Emea1Reinsurance Exclusion

The emea1reinsurance exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1reinsurance exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
