# Gulf Fleet Deductible

Every change to a gulf fleet deductible is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf fleet deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Claims team.
