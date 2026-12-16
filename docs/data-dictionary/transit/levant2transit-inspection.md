# Levant2Transit Inspection

Finance reconciles the levant2transit inspection totals against the ledger at the end of each period.
The nightly batch picks up open levant2transit inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| status code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |

Owner: Reinsurance team.
