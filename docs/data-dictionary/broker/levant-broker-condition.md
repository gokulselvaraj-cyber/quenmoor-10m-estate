# Levant Broker Condition

Every change to a levant broker condition is written to the audit table with the user id and a timestamp.
Finance reconciles the levant broker condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| created ts | ts | 26 |
| quantity | int | 9 |
| expiry date | date | 8 |
| country code | code | 2 |
| treaty ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
