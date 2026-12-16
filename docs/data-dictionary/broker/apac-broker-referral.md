# Apac Broker Referral

The nightly batch picks up open apac broker referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
