# Amer Transit Statement

Underwriting authority limits apply to the amer transit statement; amounts above the limit go to a referral queue.
Every change to a amer transit statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Claims team.
