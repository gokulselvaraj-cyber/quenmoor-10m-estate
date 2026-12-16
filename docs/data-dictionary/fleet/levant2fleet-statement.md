# Levant2Fleet Statement

The levant2fleet statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Reinsurance team.
