# Levant2Project Treaty

The levant2project treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Underwriting team.
