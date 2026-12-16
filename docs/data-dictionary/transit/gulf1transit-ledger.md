# Gulf1Transit Ledger

The nightly batch picks up open gulf1transit ledger records and carries them into the bordereau extract.
Every change to a gulf1transit ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
