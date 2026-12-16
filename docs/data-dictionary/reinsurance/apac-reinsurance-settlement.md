# Apac Reinsurance Settlement

Underwriting authority limits apply to the apac reinsurance settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac reinsurance settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Operations team.
