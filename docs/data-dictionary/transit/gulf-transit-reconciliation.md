# Gulf Transit Reconciliation

Underwriting authority limits apply to the gulf transit reconciliation; amounts above the limit go to a referral queue.
The gulf transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| status code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
