# Emea2Storage Cession

Underwriting authority limits apply to the emea2storage cession; amounts above the limit go to a referral queue.
Every change to a emea2storage cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
