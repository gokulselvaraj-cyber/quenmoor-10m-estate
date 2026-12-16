# Nordic Fleet Adjuster

The nordic fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic fleet adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
