# Gulf1Marine Invoice

The nightly batch picks up open gulf1marine invoice records and carries them into the bordereau extract.
Every change to a gulf1marine invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Reinsurance team.
