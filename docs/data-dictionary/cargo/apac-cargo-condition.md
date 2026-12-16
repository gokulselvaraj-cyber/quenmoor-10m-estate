# Apac Cargo Condition

The nightly batch picks up open apac cargo condition records and carries them into the bordereau extract.
Every change to a apac cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
