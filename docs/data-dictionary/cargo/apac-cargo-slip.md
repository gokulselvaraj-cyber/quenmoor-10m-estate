# Apac Cargo Slip

The nightly batch picks up open apac cargo slip records and carries them into the bordereau extract.
Every change to a apac cargo slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
