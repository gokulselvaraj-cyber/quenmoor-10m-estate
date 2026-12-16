# Gulf Broker Deductible

Underwriting authority limits apply to the gulf broker deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
