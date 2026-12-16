# Emea1Inland Clause

Underwriting authority limits apply to the emea1inland clause; amounts above the limit go to a referral queue.
The emea1inland clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Finance team.
