# Emea Offshore Insured

The emea offshore insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |
| created by | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Finance team.
