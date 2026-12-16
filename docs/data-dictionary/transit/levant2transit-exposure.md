# Levant2Transit Exposure

The levant2transit exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2transit exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| container count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Reinsurance team.
