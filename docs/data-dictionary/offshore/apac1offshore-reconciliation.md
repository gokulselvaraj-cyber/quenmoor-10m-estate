# Apac1Offshore Reconciliation

The nightly batch picks up open apac1offshore reconciliation records and carries them into the bordereau extract.
Every change to a apac1offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Reinsurance team.
