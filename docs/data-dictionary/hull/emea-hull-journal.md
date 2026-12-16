# Emea Hull Journal

The nightly batch picks up open emea hull journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea hull journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
