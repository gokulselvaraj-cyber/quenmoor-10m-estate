# Gulf Fleet Salvage

Every change to a gulf fleet salvage is written to the audit table with the user id and a timestamp.
The gulf fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.
