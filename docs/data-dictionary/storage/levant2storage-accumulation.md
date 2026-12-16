# Levant2Storage Accumulation

Underwriting authority limits apply to the levant2storage accumulation; amounts above the limit go to a referral queue.
Every change to a levant2storage accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |

Owner: Finance team.
