# Baltic1Cargo Tariff

Underwriting authority limits apply to the baltic1cargo tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1cargo tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Claims team.
