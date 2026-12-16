# Amer Inland Inspection

Underwriting authority limits apply to the amer inland inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open amer inland inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Operations team.
