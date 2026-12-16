# Apac Storage Claim

Every change to a apac storage claim is written to the audit table with the user id and a timestamp.
Finance reconciles the apac storage claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Reinsurance team.
