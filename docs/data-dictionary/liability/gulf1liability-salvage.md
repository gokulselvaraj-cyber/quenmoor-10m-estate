# Gulf1Liability Salvage

Underwriting authority limits apply to the gulf1liability salvage; amounts above the limit go to a referral queue.
Every change to a gulf1liability salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| broker ref | str | 14 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
