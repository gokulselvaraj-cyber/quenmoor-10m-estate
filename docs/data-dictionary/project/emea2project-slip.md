# Emea2Project Slip

The emea2project slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2project slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| contact email | str | 80 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Claims team.
