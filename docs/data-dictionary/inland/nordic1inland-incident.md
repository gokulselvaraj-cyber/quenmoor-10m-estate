# Nordic1Inland Incident

Underwriting authority limits apply to the nordic1inland incident; amounts above the limit go to a referral queue.
The nordic1inland incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| net amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
