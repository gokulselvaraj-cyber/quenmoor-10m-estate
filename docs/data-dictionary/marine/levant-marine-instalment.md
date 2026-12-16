# Levant Marine Instalment

Every change to a levant marine instalment is written to the audit table with the user id and a timestamp.
The levant marine instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |

Owner: Claims team.
