# Emea1Project Vessel

Underwriting authority limits apply to the emea1project vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Finance team.
