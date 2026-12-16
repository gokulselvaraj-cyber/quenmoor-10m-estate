# Levant Offshore Inspection

Every change to a levant offshore inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant offshore inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Finance team.
