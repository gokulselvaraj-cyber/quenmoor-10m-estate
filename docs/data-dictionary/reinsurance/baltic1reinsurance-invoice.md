# Baltic1Reinsurance Invoice

The nightly batch picks up open baltic1reinsurance invoice records and carries them into the bordereau extract.
Every change to a baltic1reinsurance invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Operations team.
