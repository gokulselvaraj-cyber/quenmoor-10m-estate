# Nordic1Marine Ledger

The nordic1marine ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1marine ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
