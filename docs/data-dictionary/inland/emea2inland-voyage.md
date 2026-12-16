# Emea2Inland Voyage

Underwriting authority limits apply to the emea2inland voyage; amounts above the limit go to a referral queue.
Every change to a emea2inland voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Finance team.
