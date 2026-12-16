# Iberia Liability Peril

Every change to a iberia liability peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia liability peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
