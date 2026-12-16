# Baltic Offshore Warranty

The baltic offshore warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic offshore warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| created by | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Claims team.
