# Levant2Inland Settlement

Underwriting authority limits apply to the levant2inland settlement; amounts above the limit go to a referral queue.
Every change to a levant2inland settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
