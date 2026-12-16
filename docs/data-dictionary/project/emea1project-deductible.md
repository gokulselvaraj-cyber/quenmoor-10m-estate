# Emea1Project Deductible

The nightly batch picks up open emea1project deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1project deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
