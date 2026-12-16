# Apac Inland Instalment

Every change to a apac inland instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac inland instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Operations team.
