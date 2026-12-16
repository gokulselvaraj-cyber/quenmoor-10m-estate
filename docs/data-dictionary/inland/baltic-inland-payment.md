# Baltic Inland Payment

The nightly batch picks up open baltic inland payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic inland payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
