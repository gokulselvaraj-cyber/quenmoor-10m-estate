# Emea Storage Premium

Finance reconciles the emea storage premium totals against the ledger at the end of each period.
Every change to a emea storage premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
