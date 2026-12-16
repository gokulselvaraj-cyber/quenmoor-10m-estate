# Iberia Transit Exposure

Underwriting authority limits apply to the iberia transit exposure; amounts above the limit go to a referral queue.
Finance reconciles the iberia transit exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
