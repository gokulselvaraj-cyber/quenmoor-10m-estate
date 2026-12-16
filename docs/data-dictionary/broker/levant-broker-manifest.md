# Levant Broker Manifest

The levant broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant broker manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
