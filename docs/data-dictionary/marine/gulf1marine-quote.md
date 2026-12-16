# Gulf1Marine Quote

The nightly batch picks up open gulf1marine quote records and carries them into the bordereau extract.
Every change to a gulf1marine quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
