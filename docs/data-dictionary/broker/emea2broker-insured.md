# Emea2Broker Insured

Finance reconciles the emea2broker insured totals against the ledger at the end of each period.
Every change to a emea2broker insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
