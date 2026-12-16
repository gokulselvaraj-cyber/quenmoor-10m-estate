# Baltic Inland Statement

The nightly batch picks up open baltic inland statement records and carries them into the bordereau extract.
Every change to a baltic inland statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| insured name | str | 60 |
| net amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
