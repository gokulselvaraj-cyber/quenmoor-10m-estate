# Baltic Offshore Ledger

The baltic offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Underwriting team.
