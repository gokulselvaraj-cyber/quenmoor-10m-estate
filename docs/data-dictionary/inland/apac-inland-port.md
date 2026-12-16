# Apac Inland Port

The apac inland port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac inland port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| net amount | dec | 15 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
