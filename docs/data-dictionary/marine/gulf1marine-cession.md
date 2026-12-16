# Gulf1Marine Cession

Underwriting authority limits apply to the gulf1marine cession; amounts above the limit go to a referral queue.
Every change to a gulf1marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
