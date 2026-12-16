# Emea Transit Surveyor

The emea transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea transit surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
