# Nordic1Liability Quote

The nordic1liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1liability quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |

Owner: Reinsurance team.
