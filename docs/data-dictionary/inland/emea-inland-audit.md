# Emea Inland Audit

The nightly batch picks up open emea inland audit records and carries them into the bordereau extract.
Finance reconciles the emea inland audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
