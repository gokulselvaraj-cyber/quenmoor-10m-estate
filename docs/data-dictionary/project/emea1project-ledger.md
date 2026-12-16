# Emea1Project Ledger

Every change to a emea1project ledger is written to the audit table with the user id and a timestamp.
The emea1project ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Operations team.
