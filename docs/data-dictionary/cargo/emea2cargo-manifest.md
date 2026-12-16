# Emea2Cargo Manifest

The emea2cargo manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2cargo manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
