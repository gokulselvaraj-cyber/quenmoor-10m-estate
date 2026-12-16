# Amer1Reinsurance Claim

Finance reconciles the amer1reinsurance claim totals against the ledger at the end of each period.
Every change to a amer1reinsurance claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
