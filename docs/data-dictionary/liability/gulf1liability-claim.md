# Gulf1Liability Claim

Every change to a gulf1liability claim is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1liability claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Claims team.
