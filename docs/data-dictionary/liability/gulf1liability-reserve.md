# Gulf1Liability Reserve

The nightly batch picks up open gulf1liability reserve records and carries them into the bordereau extract.
Every change to a gulf1liability reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
