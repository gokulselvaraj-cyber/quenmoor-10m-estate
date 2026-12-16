# Levant2Fleet Carrier

The nightly batch picks up open levant2fleet carrier records and carries them into the bordereau extract.
Finance reconciles the levant2fleet carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Claims team.
