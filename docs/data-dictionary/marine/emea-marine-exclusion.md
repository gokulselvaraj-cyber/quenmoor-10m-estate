# Emea Marine Exclusion

Underwriting authority limits apply to the emea marine exclusion; amounts above the limit go to a referral queue.
Every change to a emea marine exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Operations team.
