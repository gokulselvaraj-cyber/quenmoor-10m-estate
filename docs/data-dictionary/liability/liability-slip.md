# Liability Slip

Finance reconciles the liability slip totals against the ledger at the end of each period.
The nightly batch picks up open liability slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Claims team.
