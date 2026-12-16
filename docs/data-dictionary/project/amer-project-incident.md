# Amer Project Incident

Every change to a amer project incident is written to the audit table with the user id and a timestamp.
The amer project incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| net amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| country code | code | 2 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Underwriting team.
