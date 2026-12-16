# Levant2Cargo Currency

The nightly batch picks up open levant2cargo currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2cargo currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| peril code | code | 4 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Finance team.
