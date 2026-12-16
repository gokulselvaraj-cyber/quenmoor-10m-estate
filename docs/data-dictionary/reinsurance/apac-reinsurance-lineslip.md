# Apac Reinsurance Lineslip

Underwriting authority limits apply to the apac reinsurance lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open apac reinsurance lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
