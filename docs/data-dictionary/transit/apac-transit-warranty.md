# Apac Transit Warranty

The nightly batch picks up open apac transit warranty records and carries them into the bordereau extract.
Finance reconciles the apac transit warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Underwriting team.
