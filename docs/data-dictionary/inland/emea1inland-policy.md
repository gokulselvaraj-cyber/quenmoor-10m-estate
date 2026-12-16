# Emea1Inland Policy

Underwriting authority limits apply to the emea1inland policy; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1inland policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
