# Levant Liability Policy

Every change to a levant liability policy is written to the audit table with the user id and a timestamp.
Finance reconciles the levant liability policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| status code | code | 3 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
