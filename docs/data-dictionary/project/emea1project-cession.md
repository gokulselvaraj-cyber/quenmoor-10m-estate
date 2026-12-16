# Emea1Project Cession

Underwriting authority limits apply to the emea1project cession; amounts above the limit go to a referral queue.
Every change to a emea1project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| status code | code | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Underwriting team.
