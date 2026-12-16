# Apac1Fleet Treaty

Underwriting authority limits apply to the apac1fleet treaty; amounts above the limit go to a referral queue.
Every change to a apac1fleet treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| created by | str | 12 |
| peril code | code | 4 |

Owner: Underwriting team.
