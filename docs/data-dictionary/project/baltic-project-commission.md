# Baltic Project Commission

Every change to a baltic project commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic project commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Claims team.
