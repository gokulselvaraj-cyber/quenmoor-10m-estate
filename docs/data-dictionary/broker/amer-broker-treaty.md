# Amer Broker Treaty

Every change to a amer broker treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer broker treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Operations team.
