# Iberia Storage Journal

The nightly batch picks up open iberia storage journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
