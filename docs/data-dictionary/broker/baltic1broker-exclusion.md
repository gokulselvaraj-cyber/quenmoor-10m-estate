# Baltic1Broker Exclusion

Underwriting authority limits apply to the baltic1broker exclusion; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
