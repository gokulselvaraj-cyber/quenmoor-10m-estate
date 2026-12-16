# Baltic Inland Manifest

Finance reconciles the baltic inland manifest totals against the ledger at the end of each period.
Every change to a baltic inland manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| vessel name | str | 40 |
| country code | code | 2 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
