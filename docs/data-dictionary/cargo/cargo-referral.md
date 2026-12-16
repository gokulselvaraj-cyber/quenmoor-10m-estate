# Cargo Referral

Underwriting authority limits apply to the cargo referral; amounts above the limit go to a referral queue.
Every change to a cargo referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| status code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Underwriting team.
