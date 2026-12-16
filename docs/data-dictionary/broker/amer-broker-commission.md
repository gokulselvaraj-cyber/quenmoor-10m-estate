# Amer Broker Commission

Underwriting authority limits apply to the amer broker commission; amounts above the limit go to a referral queue.
Every change to a amer broker commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
