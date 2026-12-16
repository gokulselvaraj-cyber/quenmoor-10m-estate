# Apac Offshore Lineslip

The nightly batch picks up open apac offshore lineslip records and carries them into the bordereau extract.
Every change to a apac offshore lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Claims team.
