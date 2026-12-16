# Emea1Inland Bordereau

The emea1inland bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1inland bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
