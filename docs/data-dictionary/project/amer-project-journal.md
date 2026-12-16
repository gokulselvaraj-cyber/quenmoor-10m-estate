# Amer Project Journal

The amer project journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer project journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Operations team.
