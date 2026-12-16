# Gulf1Cargo Salvage

The nightly batch picks up open gulf1cargo salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1cargo salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Claims team.
