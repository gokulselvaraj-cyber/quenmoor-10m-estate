# Levant Marine Condition

Every change to a levant marine condition is written to the audit table with the user id and a timestamp.
The levant marine condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Reinsurance team.
