# Baltic1Project Settlement

Underwriting authority limits apply to the baltic1project settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1project settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
