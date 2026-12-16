# Apac1Hull Binder

Every change to a apac1hull binder is written to the audit table with the user id and a timestamp.
The apac1hull binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
