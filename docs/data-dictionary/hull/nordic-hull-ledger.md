# Nordic Hull Ledger

The nightly batch picks up open nordic hull ledger records and carries them into the bordereau extract.
Every change to a nordic hull ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 16 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| insured name | str | 60 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Operations team.
