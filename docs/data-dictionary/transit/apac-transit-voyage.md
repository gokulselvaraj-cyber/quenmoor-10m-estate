# Apac Transit Voyage

Every change to a apac transit voyage is written to the audit table with the user id and a timestamp.
Every change to a apac transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
