# Baltic Fleet Currency

The nightly batch picks up open baltic fleet currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
