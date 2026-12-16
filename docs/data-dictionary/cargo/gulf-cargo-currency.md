# Gulf Cargo Currency

The gulf cargo currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Underwriting team.
