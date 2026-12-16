# Transit Route

Every change to a transit route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open transit route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| priority | int | 3 |
| line count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Reinsurance team.
