# Fleet Incident

The fleet incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open fleet incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| created by | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Underwriting team.
