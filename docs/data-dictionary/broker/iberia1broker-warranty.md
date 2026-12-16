# Iberia1Broker Warranty

Underwriting authority limits apply to the iberia1broker warranty; amounts above the limit go to a referral queue.
Every change to a iberia1broker warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Operations team.
