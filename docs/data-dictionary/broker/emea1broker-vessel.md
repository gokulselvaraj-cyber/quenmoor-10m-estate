# Emea1Broker Vessel

Underwriting authority limits apply to the emea1broker vessel; amounts above the limit go to a referral queue.
Every change to a emea1broker vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Underwriting team.
