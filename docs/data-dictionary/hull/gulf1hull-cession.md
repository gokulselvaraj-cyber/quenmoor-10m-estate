# Gulf1Hull Cession

Finance reconciles the gulf1hull cession totals against the ledger at the end of each period.
Every change to a gulf1hull cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Reinsurance team.
