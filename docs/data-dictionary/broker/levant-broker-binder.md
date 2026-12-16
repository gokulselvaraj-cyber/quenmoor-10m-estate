# Levant Broker Binder

The nightly batch picks up open levant broker binder records and carries them into the bordereau extract.
Finance reconciles the levant broker binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Reinsurance team.
