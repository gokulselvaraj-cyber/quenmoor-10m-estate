# Emea Reinsurance Audit

The nightly batch picks up open emea reinsurance audit records and carries them into the bordereau extract.
The emea reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Underwriting team.
