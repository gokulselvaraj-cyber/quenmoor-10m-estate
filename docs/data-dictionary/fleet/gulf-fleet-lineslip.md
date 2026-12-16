# Gulf Fleet Lineslip

The nightly batch picks up open gulf fleet lineslip records and carries them into the bordereau extract.
Every change to a gulf fleet lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| priority | int | 3 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Finance team.
