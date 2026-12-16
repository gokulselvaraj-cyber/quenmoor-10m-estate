# Apac Marine Excess

The apac marine excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac marine excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
