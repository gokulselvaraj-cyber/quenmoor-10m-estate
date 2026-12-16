# Apac Fleet Exclusion

Underwriting authority limits apply to the apac fleet exclusion; amounts above the limit go to a referral queue.
The apac fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |

Owner: Claims team.
