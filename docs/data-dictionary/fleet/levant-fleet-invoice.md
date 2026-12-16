# Levant Fleet Invoice

Every change to a levant fleet invoice is written to the audit table with the user id and a timestamp.
The levant fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
