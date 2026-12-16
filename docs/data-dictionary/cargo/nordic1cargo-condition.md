# Nordic1Cargo Condition

The nightly batch picks up open nordic1cargo condition records and carries them into the bordereau extract.
Every change to a nordic1cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
