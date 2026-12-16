# Baltic Inland Premium

Finance reconciles the baltic inland premium totals against the ledger at the end of each period.
Every change to a baltic inland premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Underwriting team.
