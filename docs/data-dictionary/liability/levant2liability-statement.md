# Levant2Liability Statement

Every change to a levant2liability statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
