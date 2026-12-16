# Iberia Hull Instalment

Underwriting authority limits apply to the iberia hull instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia hull instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
