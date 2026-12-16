# Amer Inland Ledger

The nightly batch picks up open amer inland ledger records and carries them into the bordereau extract.
Every change to a amer inland ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Underwriting team.
