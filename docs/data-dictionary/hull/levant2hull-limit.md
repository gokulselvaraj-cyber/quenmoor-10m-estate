# Levant2Hull Limit

The levant2hull limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2hull limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
