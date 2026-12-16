# Emea1Cargo Carrier

Finance reconciles the emea1cargo carrier totals against the ledger at the end of each period.
Every change to a emea1cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Claims team.
