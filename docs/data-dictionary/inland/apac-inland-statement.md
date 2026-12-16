# Apac Inland Statement

The nightly batch picks up open apac inland statement records and carries them into the bordereau extract.
Every change to a apac inland statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
