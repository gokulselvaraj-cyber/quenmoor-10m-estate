# Baltic Hull Insured

Every change to a baltic hull insured is written to the audit table with the user id and a timestamp.
Every change to a baltic hull insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Underwriting team.
