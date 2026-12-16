# Levant2Storage Inspection

The levant2storage inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
