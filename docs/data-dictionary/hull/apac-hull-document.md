# Apac Hull Document

Underwriting authority limits apply to the apac hull document; amounts above the limit go to a referral queue.
The nightly batch picks up open apac hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Underwriting team.
