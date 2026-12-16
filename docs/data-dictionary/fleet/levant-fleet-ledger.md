# Levant Fleet Ledger

The levant fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant fleet ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Operations team.
