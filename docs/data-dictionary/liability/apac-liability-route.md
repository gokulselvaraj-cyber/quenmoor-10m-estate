# Apac Liability Route

The nightly batch picks up open apac liability route records and carries them into the bordereau extract.
The nightly batch picks up open apac liability route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Claims team.
