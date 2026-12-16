# Gulf Marine Invoice

Underwriting authority limits apply to the gulf marine invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf marine invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
