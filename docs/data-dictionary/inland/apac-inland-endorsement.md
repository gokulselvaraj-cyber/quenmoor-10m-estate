# Apac Inland Endorsement

Underwriting authority limits apply to the apac inland endorsement; amounts above the limit go to a referral queue.
Every change to a apac inland endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Finance team.
