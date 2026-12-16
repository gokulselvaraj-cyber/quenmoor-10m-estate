# Baltic Cargo Voyage

Underwriting authority limits apply to the baltic cargo voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic cargo voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
