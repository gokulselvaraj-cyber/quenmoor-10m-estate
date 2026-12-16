# Emea2Transit Peril

The nightly batch picks up open emea2transit peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2transit peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |

Owner: Reinsurance team.
