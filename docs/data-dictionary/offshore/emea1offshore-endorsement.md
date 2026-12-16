# Emea1Offshore Endorsement

Every change to a emea1offshore endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1offshore endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| remarks | str | 120 |
| settlement date | date | 8 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Claims team.
