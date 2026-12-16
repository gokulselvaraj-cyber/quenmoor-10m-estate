# Gulf1Storage Audit

Underwriting authority limits apply to the gulf1storage audit; amounts above the limit go to a referral queue.
The gulf1storage audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
