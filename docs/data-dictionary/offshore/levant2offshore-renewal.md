# Levant2Offshore Renewal

Underwriting authority limits apply to the levant2offshore renewal; amounts above the limit go to a referral queue.
Every change to a levant2offshore renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 10 |
| expiry date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Operations team.
