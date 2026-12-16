# Amer1Inland Incident

The nightly batch picks up open amer1inland incident records and carries them into the bordereau extract.
Every change to a amer1inland incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Operations team.
