# Iberia Hull Hold

The nightly batch picks up open iberia hull hold records and carries them into the bordereau extract.
Every change to a iberia hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| net amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Finance team.
