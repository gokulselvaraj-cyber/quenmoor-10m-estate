# Amer Marine Instalment

Every change to a amer marine instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer marine instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| container count | int | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Underwriting team.
