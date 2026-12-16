# Gulf Storage Certificate

The nightly batch picks up open gulf storage certificate records and carries them into the bordereau extract.
Finance reconciles the gulf storage certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
