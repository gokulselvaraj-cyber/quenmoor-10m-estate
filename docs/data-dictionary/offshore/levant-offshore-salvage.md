# Levant Offshore Salvage

Underwriting authority limits apply to the levant offshore salvage; amounts above the limit go to a referral queue.
Every change to a levant offshore salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Reinsurance team.
