# Apac Cargo Allocation

The nightly batch picks up open apac cargo allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac cargo allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| currency code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.
