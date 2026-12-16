# Gulf1Fleet Rate

Finance reconciles the gulf1fleet rate totals against the ledger at the end of each period.
Every change to a gulf1fleet rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Underwriting team.
