# Amer1Broker Reconciliation

Underwriting authority limits apply to the amer1broker reconciliation; amounts above the limit go to a referral queue.
Every change to a amer1broker reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| quantity | int | 9 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Finance team.
