# Iberia Marine Excess

Every change to a iberia marine excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia marine excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
