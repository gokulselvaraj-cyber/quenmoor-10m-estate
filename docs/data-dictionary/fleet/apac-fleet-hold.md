# Apac Fleet Hold

The nightly batch picks up open apac fleet hold records and carries them into the bordereau extract.
Every change to a apac fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Finance team.
