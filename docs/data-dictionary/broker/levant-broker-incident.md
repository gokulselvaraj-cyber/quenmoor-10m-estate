# Levant Broker Incident

Every change to a levant broker incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant broker incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
