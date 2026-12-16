# Levant2Inland Audit

Every change to a levant2inland audit is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2inland audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
