# Apac1Broker Salvage

Underwriting authority limits apply to the apac1broker salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1broker salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Reinsurance team.
