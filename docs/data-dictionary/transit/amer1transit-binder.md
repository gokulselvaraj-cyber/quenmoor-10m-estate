# Amer1Transit Binder

Underwriting authority limits apply to the amer1transit binder; amounts above the limit go to a referral queue.
Finance reconciles the amer1transit binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Claims team.
