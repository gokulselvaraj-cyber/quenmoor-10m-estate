# Apac1Inland Instalment

Underwriting authority limits apply to the apac1inland instalment; amounts above the limit go to a referral queue.
The apac1inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
