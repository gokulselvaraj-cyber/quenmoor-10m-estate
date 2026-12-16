# Gulf Fleet Bordereau

The nightly batch picks up open gulf fleet bordereau records and carries them into the bordereau extract.
The gulf fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| effective date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
