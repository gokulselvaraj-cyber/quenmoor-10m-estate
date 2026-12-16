# Amer Marine Incident

Every change to a amer marine incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer marine incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Operations team.
