# Amer Transit Quote

Underwriting authority limits apply to the amer transit quote; amounts above the limit go to a referral queue.
The nightly batch picks up open amer transit quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Operations team.
