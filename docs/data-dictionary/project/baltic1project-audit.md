# Baltic1Project Audit

The baltic1project audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| effective date | date | 8 |

Owner: Underwriting team.
