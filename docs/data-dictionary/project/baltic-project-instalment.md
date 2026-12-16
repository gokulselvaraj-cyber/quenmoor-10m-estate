# Baltic Project Instalment

The nightly batch picks up open baltic project instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic project instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| line count | int | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
