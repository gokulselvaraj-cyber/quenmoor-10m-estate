# Apac Inland Ledger

The nightly batch picks up open apac inland ledger records and carries them into the bordereau extract.
The nightly batch picks up open apac inland ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| net amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Underwriting team.
