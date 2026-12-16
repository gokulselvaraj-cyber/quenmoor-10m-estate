# Iberia Inland Limit

Finance reconciles the iberia inland limit totals against the ledger at the end of each period.
The nightly batch picks up open iberia inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Claims team.
