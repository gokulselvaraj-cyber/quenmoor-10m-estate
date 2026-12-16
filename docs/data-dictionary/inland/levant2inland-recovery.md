# Levant2Inland Recovery

Every change to a levant2inland recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2inland recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| priority | int | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Reinsurance team.
