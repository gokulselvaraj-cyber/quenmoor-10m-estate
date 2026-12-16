# Apac Transit Document

The nightly batch picks up open apac transit document records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac transit document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Finance team.
