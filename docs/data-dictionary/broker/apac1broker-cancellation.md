# Apac1Broker Cancellation

The nightly batch picks up open apac1broker cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1broker cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
