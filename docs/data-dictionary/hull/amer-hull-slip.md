# Amer Hull Slip

The nightly batch picks up open amer hull slip records and carries them into the bordereau extract.
Finance reconciles the amer hull slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
