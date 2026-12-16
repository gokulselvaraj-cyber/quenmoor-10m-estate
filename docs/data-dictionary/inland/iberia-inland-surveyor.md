# Iberia Inland Surveyor

Underwriting authority limits apply to the iberia inland surveyor; amounts above the limit go to a referral queue.
Every change to a iberia inland surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Claims team.
