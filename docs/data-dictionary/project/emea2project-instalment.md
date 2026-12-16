# Emea2Project Instalment

Every change to a emea2project instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2project instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Claims team.
