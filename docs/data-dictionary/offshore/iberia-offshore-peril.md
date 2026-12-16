# Iberia Offshore Peril

Every change to a iberia offshore peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia offshore peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
