# Baltic1Inland Coverage

Finance reconciles the baltic1inland coverage totals against the ledger at the end of each period.
Every change to a baltic1inland coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Claims team.
