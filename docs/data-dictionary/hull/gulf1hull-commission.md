# Gulf1Hull Commission

Every change to a gulf1hull commission is written to the audit table with the user id and a timestamp.
The gulf1hull commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Underwriting team.
