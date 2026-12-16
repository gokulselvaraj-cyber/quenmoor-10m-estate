# Amer1Storage Inspection

Every change to a amer1storage inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Claims team.
