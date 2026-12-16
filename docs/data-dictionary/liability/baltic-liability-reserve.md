# Baltic Liability Reserve

The nightly batch picks up open baltic liability reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic liability reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Reinsurance team.
