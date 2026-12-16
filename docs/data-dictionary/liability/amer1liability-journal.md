# Amer1Liability Journal

Underwriting authority limits apply to the amer1liability journal; amounts above the limit go to a referral queue.
The amer1liability journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Underwriting team.
