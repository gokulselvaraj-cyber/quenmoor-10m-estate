# Iberia1Storage Invoice

The iberia1storage invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 16 |
| priority | int | 3 |
| created by | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Underwriting team.
