# Emea Marine Referral

Finance reconciles the emea marine referral totals against the ledger at the end of each period.
The nightly batch picks up open emea marine referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
