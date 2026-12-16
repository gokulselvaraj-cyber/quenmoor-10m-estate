# Nordic1Hull Journal

The nordic1hull journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1hull journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
