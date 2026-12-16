# Amer1Fleet Accumulation

Underwriting authority limits apply to the amer1fleet accumulation; amounts above the limit go to a referral queue.
Every change to a amer1fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Claims team.
