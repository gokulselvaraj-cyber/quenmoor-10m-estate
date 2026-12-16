# Emea2Transit Depot

The nightly batch picks up open emea2transit depot records and carries them into the bordereau extract.
Every change to a emea2transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| insured name | str | 60 |
| line count | int | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
