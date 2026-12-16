# Emea1Broker Warranty

Every change to a emea1broker warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1broker warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
