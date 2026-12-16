# Apac Hull Audit

The nightly batch picks up open apac hull audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
