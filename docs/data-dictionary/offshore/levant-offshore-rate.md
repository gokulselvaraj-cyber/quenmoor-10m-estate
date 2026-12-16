# Levant Offshore Rate

Finance reconciles the levant offshore rate totals against the ledger at the end of each period.
The nightly batch picks up open levant offshore rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Operations team.
