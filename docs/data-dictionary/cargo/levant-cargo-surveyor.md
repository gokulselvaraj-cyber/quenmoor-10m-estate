# Levant Cargo Surveyor

The nightly batch picks up open levant cargo surveyor records and carries them into the bordereau extract.
Every change to a levant cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| net amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
