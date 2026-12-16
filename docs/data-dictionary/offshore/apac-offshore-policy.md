# Apac Offshore Policy

The nightly batch picks up open apac offshore policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac offshore policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Finance team.
