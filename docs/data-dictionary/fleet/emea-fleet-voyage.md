# Emea Fleet Voyage

Every change to a emea fleet voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea fleet voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| priority | int | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Claims team.
