# Iberia Storage Lineslip

Every change to a iberia storage lineslip is written to the audit table with the user id and a timestamp.
Every change to a iberia storage lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Underwriting team.
