# Levant2Offshore Endorsement

The nightly batch picks up open levant2offshore endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Operations team.
