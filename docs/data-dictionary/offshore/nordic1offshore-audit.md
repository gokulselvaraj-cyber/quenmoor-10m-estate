# Nordic1Offshore Audit

The nightly batch picks up open nordic1offshore audit records and carries them into the bordereau extract.
Finance reconciles the nordic1offshore audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Claims team.
