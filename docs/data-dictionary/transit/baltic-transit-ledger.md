# Baltic Transit Ledger

The nightly batch picks up open baltic transit ledger records and carries them into the bordereau extract.
Every change to a baltic transit ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
