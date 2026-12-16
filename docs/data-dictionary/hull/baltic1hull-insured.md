# Baltic1Hull Insured

The nightly batch picks up open baltic1hull insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1hull insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Claims team.
