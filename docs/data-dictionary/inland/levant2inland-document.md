# Levant2Inland Document

The nightly batch picks up open levant2inland document records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2inland document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.
