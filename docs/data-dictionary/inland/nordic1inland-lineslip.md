# Nordic1Inland Lineslip

The nightly batch picks up open nordic1inland lineslip records and carries them into the bordereau extract.
Every change to a nordic1inland lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Claims team.
