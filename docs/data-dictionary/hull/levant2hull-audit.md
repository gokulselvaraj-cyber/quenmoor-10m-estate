# Levant2Hull Audit

Finance reconciles the levant2hull audit totals against the ledger at the end of each period.
The nightly batch picks up open levant2hull audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Underwriting team.
