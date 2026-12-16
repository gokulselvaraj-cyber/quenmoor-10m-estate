# Levant2Broker Salvage

Underwriting authority limits apply to the levant2broker salvage; amounts above the limit go to a referral queue.
Every change to a levant2broker salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created by | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Finance team.
