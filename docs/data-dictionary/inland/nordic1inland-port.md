# Nordic1Inland Port

Every change to a nordic1inland port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1inland port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
