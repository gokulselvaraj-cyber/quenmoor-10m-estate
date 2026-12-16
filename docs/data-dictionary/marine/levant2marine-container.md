# Levant2Marine Container

Every change to a levant2marine container is written to the audit table with the user id and a timestamp.
The levant2marine container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
