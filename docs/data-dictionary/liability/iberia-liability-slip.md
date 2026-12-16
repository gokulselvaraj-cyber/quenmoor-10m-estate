# Iberia Liability Slip

Underwriting authority limits apply to the iberia liability slip; amounts above the limit go to a referral queue.
Every change to a iberia liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| status code | code | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Finance team.
