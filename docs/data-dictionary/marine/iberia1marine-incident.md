# Iberia1Marine Incident

The nightly batch picks up open iberia1marine incident records and carries them into the bordereau extract.
The iberia1marine incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| remarks | str | 120 |
| priority | int | 3 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |

Owner: Finance team.
