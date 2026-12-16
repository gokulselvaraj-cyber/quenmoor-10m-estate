# Emea2Fleet Endorsement

Every change to a emea2fleet endorsement is written to the audit table with the user id and a timestamp.
The emea2fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
