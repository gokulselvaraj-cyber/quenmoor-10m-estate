# Baltic1Offshore Carrier

The nightly batch picks up open baltic1offshore carrier records and carries them into the bordereau extract.
Every change to a baltic1offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Claims team.
