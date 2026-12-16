# Emea1Transit Exposure

Every change to a emea1transit exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1transit exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
