# Baltic1Hull Rate

Every change to a baltic1hull rate is written to the audit table with the user id and a timestamp.
The baltic1hull rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
