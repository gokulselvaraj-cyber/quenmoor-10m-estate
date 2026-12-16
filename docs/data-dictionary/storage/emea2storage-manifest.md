# Emea2Storage Manifest

The nightly batch picks up open emea2storage manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2storage manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
