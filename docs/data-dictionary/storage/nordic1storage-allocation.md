# Nordic1Storage Allocation

The nightly batch picks up open nordic1storage allocation records and carries them into the bordereau extract.
Every change to a nordic1storage allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Claims team.
