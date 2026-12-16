# Gulf1Inland Audit

Finance reconciles the gulf1inland audit totals against the ledger at the end of each period.
Every change to a gulf1inland audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
