# Levant Fleet Reserve

Every change to a levant fleet reserve is written to the audit table with the user id and a timestamp.
The levant fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
