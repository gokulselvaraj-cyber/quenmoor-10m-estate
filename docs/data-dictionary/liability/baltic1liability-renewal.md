# Baltic1Liability Renewal

Every change to a baltic1liability renewal is written to the audit table with the user id and a timestamp.
The baltic1liability renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Operations team.
