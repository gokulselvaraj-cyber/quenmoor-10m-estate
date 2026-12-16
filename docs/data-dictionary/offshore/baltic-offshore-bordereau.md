# Baltic Offshore Bordereau

Every change to a baltic offshore bordereau is written to the audit table with the user id and a timestamp.
Every change to a baltic offshore bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Finance team.
