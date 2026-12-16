# Iberia Reinsurance Endorsement

The iberia reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| priority | int | 3 |
| created ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Finance team.
