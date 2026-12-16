# Emea Storage Carrier

Underwriting authority limits apply to the emea storage carrier; amounts above the limit go to a referral queue.
Every change to a emea storage carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
