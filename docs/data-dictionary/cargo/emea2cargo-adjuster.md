# Emea2Cargo Adjuster

The nightly batch picks up open emea2cargo adjuster records and carries them into the bordereau extract.
Every change to a emea2cargo adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
