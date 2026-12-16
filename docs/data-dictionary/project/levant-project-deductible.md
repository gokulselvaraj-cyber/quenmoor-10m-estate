# Levant Project Deductible

Underwriting authority limits apply to the levant project deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open levant project deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
