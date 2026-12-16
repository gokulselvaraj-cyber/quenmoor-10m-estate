# Amer1Storage Cancellation

Every change to a amer1storage cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1storage cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| container count | int | 5 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
