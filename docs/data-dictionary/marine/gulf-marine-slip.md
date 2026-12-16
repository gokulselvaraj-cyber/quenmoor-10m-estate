# Gulf Marine Slip

The nightly batch picks up open gulf marine slip records and carries them into the bordereau extract.
Finance reconciles the gulf marine slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Underwriting team.
