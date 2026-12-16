# Emea Liability Premium

Underwriting authority limits apply to the emea liability premium; amounts above the limit go to a referral queue.
Every change to a emea liability premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| created by | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.
