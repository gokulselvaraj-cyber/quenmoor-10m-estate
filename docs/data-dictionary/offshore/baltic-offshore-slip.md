# Baltic Offshore Slip

The baltic offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
