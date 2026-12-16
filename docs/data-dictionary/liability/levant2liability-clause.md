# Levant2Liability Clause

The nightly batch picks up open levant2liability clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2liability clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| remarks | str | 120 |

Owner: Finance team.
