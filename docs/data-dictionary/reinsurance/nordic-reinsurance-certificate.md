# Nordic Reinsurance Certificate

Every change to a nordic reinsurance certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic reinsurance certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| remarks | str | 120 |
| created ts | ts | 26 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Reinsurance team.
