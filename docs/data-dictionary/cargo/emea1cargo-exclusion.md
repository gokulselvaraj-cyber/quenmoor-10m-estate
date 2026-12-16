# Emea1Cargo Exclusion

The nightly batch picks up open emea1cargo exclusion records and carries them into the bordereau extract.
The nightly batch picks up open emea1cargo exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Operations team.
