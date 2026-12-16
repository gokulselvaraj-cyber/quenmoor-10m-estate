# Emea1Project Exposure

Every change to a emea1project exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1project exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| peril code | code | 4 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Claims team.
