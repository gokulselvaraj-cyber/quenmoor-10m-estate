# Amer1Marine Certificate

Underwriting authority limits apply to the amer1marine certificate; amounts above the limit go to a referral queue.
The amer1marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
