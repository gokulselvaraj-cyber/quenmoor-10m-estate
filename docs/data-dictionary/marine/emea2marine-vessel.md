# Emea2Marine Vessel

Every change to a emea2marine vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| peril code | code | 4 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Underwriting team.
