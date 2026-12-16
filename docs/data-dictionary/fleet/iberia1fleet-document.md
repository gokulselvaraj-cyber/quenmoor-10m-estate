# Iberia1Fleet Document

Underwriting authority limits apply to the iberia1fleet document; amounts above the limit go to a referral queue.
Every change to a iberia1fleet document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Claims team.
