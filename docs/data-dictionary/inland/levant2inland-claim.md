# Levant2Inland Claim

Every change to a levant2inland claim is written to the audit table with the user id and a timestamp.
The levant2inland claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Reinsurance team.
