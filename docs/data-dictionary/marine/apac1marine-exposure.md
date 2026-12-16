# Apac1Marine Exposure

Finance reconciles the apac1marine exposure totals against the ledger at the end of each period.
Every change to a apac1marine exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Underwriting team.
