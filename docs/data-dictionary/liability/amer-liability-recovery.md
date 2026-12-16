# Amer Liability Recovery

Every change to a amer liability recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Underwriting team.
