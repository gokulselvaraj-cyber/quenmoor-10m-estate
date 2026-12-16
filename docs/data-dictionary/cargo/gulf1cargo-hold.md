# Gulf1Cargo Hold

Every change to a gulf1cargo hold is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 10 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
