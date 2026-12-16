# Emea Hull Ledger

Underwriting authority limits apply to the emea hull ledger; amounts above the limit go to a referral queue.
The emea hull ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
