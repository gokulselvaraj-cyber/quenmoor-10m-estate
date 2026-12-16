# Emea Broker Treaty

Every change to a emea broker treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea broker treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Claims team.
