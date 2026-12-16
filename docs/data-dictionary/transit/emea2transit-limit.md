# Emea2Transit Limit

The nightly batch picks up open emea2transit limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2transit limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Operations team.
