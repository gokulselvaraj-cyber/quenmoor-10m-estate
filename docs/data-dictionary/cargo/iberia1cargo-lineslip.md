# Iberia1Cargo Lineslip

Underwriting authority limits apply to the iberia1cargo lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1cargo lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
