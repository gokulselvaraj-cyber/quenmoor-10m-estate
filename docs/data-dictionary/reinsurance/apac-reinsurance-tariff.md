# Apac Reinsurance Tariff

Every change to a apac reinsurance tariff is written to the audit table with the user id and a timestamp.
The apac reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| contact email | str | 80 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
