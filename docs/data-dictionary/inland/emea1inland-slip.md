# Emea1Inland Slip

Underwriting authority limits apply to the emea1inland slip; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1inland slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| priority | int | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Finance team.
