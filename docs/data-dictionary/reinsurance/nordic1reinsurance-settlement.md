# Nordic1Reinsurance Settlement

Finance reconciles the nordic1reinsurance settlement totals against the ledger at the end of each period.
The nightly batch picks up open nordic1reinsurance settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| priority | int | 3 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
