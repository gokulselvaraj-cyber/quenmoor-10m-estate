# Iberia Project Inspection

Underwriting authority limits apply to the iberia project inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia project inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| line count | int | 5 |
| vessel name | str | 40 |
| country code | code | 2 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Finance team.
