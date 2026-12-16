# Broker Reserve

Underwriting authority limits apply to the broker reserve; amounts above the limit go to a referral queue.
Every change to a broker reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Underwriting team.
