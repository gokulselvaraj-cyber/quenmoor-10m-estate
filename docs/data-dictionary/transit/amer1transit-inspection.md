# Amer1Transit Inspection

Underwriting authority limits apply to the amer1transit inspection; amounts above the limit go to a referral queue.
The amer1transit inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Underwriting team.
