# Emea1Liability Currency

The nightly batch picks up open emea1liability currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1liability currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Finance team.
