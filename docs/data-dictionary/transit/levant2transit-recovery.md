# Levant2Transit Recovery

The nightly batch picks up open levant2transit recovery records and carries them into the bordereau extract.
Finance reconciles the levant2transit recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
