# Baltic1Inland Carrier

Underwriting authority limits apply to the baltic1inland carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1inland carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
