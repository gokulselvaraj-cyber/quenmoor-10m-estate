# Levant2Storage Route

Every change to a levant2storage route is written to the audit table with the user id and a timestamp.
The levant2storage route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Underwriting team.
