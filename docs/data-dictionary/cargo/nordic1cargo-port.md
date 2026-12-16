# Nordic1Cargo Port

The nightly batch picks up open nordic1cargo port records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1cargo port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Underwriting team.
