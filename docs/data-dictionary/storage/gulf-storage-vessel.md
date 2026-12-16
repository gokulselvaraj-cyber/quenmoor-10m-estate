# Gulf Storage Vessel

Every change to a gulf storage vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf storage vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Underwriting team.
