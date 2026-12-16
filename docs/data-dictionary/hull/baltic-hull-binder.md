# Baltic Hull Binder

The nightly batch picks up open baltic hull binder records and carries them into the bordereau extract.
Every change to a baltic hull binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Claims team.
