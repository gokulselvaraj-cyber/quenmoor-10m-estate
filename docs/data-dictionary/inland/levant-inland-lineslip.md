# Levant Inland Lineslip

Every change to a levant inland lineslip is written to the audit table with the user id and a timestamp.
Every change to a levant inland lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
