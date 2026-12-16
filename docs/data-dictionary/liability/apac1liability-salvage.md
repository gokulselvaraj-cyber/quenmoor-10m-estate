# Apac1Liability Salvage

Every change to a apac1liability salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1liability salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
