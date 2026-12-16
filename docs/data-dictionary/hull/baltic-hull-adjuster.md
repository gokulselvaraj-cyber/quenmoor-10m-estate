# Baltic Hull Adjuster

The nightly batch picks up open baltic hull adjuster records and carries them into the bordereau extract.
The nightly batch picks up open baltic hull adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Claims team.
