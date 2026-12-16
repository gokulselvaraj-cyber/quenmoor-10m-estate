# Emea1Storage Carrier

Every change to a emea1storage carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1storage carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| cargo class | code | 4 |

Owner: Reinsurance team.
