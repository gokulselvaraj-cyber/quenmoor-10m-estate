# Baltic1Storage Deductible

Underwriting authority limits apply to the baltic1storage deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1storage deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
