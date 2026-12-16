# Emea2Marine Quote

Every change to a emea2marine quote is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Reinsurance team.
