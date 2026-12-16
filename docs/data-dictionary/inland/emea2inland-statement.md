# Emea2Inland Statement

Underwriting authority limits apply to the emea2inland statement; amounts above the limit go to a referral queue.
Finance reconciles the emea2inland statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Underwriting team.
