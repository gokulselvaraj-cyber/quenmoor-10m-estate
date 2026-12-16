# Cargo Reserve

Every change to a cargo reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open cargo reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
