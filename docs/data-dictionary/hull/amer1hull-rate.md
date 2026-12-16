# Amer1Hull Rate

Every change to a amer1hull rate is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1hull rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Claims team.
