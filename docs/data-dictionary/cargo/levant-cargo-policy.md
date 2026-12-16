# Levant Cargo Policy

The nightly batch picks up open levant cargo policy records and carries them into the bordereau extract.
The levant cargo policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
