# Nordic Inland Carrier

Underwriting authority limits apply to the nordic inland carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic inland carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Underwriting team.
