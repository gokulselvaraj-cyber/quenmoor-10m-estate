# Amer1Storage Clause

The amer1storage clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1storage clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| currency code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
