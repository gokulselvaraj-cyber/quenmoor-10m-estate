# Iberia1Hull Slip

The nightly batch picks up open iberia1hull slip records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Finance team.
