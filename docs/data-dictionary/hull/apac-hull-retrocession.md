# Apac Hull Retrocession

The nightly batch picks up open apac hull retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Claims team.
