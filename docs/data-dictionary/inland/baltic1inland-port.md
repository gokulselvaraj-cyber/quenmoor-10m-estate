# Baltic1Inland Port

Every change to a baltic1inland port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1inland port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
