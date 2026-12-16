# Levant2Project Premium

The levant2project premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2project premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Claims team.
