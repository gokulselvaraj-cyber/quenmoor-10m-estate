# Emea1Cargo Slip

Finance reconciles the emea1cargo slip totals against the ledger at the end of each period.
The nightly batch picks up open emea1cargo slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Reinsurance team.
