# Apac1Hull Renewal

The nightly batch picks up open apac1hull renewal records and carries them into the bordereau extract.
The apac1hull renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| effective date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Operations team.
