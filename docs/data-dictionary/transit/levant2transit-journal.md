# Levant2Transit Journal

Every change to a levant2transit journal is written to the audit table with the user id and a timestamp.
The levant2transit journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Underwriting team.
