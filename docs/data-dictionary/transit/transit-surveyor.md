# Transit Surveyor

The nightly batch picks up open transit surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the transit surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Underwriting team.
