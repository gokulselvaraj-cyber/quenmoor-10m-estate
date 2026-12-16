# Baltic Inland Depot

The baltic inland depot is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic inland depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.
