# Gulf1Project Condition

The nightly batch picks up open gulf1project condition records and carries them into the bordereau extract.
Every change to a gulf1project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Underwriting team.
