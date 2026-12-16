# Emea Reinsurance Binder

Underwriting authority limits apply to the emea reinsurance binder; amounts above the limit go to a referral queue.
The nightly batch picks up open emea reinsurance binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cargo class | code | 4 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
