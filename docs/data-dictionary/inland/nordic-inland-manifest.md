# Nordic Inland Manifest

Underwriting authority limits apply to the nordic inland manifest; amounts above the limit go to a referral queue.
The nordic inland manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| priority | int | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Operations team.
