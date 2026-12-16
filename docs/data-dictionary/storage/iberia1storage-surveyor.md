# Iberia1Storage Surveyor

The nightly batch picks up open iberia1storage surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1storage surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| country code | code | 2 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Finance team.
