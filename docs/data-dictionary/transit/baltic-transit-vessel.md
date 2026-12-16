# Baltic Transit Vessel

The nightly batch picks up open baltic transit vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic transit vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| cargo class | code | 4 |
| created by | str | 12 |
| currency code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Claims team.
