# Levant2Broker Endorsement

Underwriting authority limits apply to the levant2broker endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2broker endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Finance team.
