# Levant2Hull Deductible

The nightly batch picks up open levant2hull deductible records and carries them into the bordereau extract.
Every change to a levant2hull deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Finance team.
