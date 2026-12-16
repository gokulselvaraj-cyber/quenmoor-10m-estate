# Apac Reinsurance Inspection

Finance reconciles the apac reinsurance inspection totals against the ledger at the end of each period.
The nightly batch picks up open apac reinsurance inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Claims team.
