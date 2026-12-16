# Iberia Fleet Condition

The nightly batch picks up open iberia fleet condition records and carries them into the bordereau extract.
Finance reconciles the iberia fleet condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
