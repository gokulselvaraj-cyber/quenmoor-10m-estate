# Levant Storage Endorsement

The nightly batch picks up open levant storage endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant storage endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| line count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Claims team.
