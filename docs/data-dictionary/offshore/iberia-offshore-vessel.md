# Iberia Offshore Vessel

Every change to a iberia offshore vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia offshore vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| line count | int | 5 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
