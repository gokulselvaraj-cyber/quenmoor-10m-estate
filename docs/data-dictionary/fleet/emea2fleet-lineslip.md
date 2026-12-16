# Emea2Fleet Lineslip

Every change to a emea2fleet lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2fleet lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| currency code | code | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
