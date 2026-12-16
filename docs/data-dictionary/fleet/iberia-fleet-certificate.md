# Iberia Fleet Certificate

Underwriting authority limits apply to the iberia fleet certificate; amounts above the limit go to a referral queue.
Every change to a iberia fleet certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| container count | int | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
