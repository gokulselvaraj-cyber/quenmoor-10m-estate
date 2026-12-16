# Levant2Offshore Insured

The nightly batch picks up open levant2offshore insured records and carries them into the bordereau extract.
Every change to a levant2offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| line count | int | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |

Owner: Finance team.
