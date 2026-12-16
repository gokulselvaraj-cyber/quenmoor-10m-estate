# Emea2Reinsurance Referral

The nightly batch picks up open emea2reinsurance referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2reinsurance referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
