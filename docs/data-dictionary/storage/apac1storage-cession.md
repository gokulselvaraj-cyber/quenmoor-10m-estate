# Apac1Storage Cession

Every change to a apac1storage cession is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1storage cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
