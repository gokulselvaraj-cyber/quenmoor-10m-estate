# Transit Reserve

The nightly batch picks up open transit reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the transit reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Operations team.
