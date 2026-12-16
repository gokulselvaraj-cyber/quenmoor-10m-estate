# Levant Broker Journal

Underwriting authority limits apply to the levant broker journal; amounts above the limit go to a referral queue.
Every change to a levant broker journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Underwriting team.
