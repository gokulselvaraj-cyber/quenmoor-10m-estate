# Gulf1Storage Deductible

The nightly batch picks up open gulf1storage deductible records and carries them into the bordereau extract.
The gulf1storage deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Underwriting team.
