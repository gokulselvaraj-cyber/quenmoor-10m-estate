# Nordic1Marine Deductible

The nightly batch picks up open nordic1marine deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1marine deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
