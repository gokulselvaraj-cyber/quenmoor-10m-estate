# Nordic1Marine Cession

The nordic1marine cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
