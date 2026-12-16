# Apac Marine Commission

Every change to a apac marine commission is written to the audit table with the user id and a timestamp.
Finance reconciles the apac marine commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
