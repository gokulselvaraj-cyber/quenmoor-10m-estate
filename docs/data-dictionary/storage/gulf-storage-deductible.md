# Gulf Storage Deductible

Underwriting authority limits apply to the gulf storage deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf storage deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
