# Nordic Storage Accumulation

The nightly batch picks up open nordic storage accumulation records and carries them into the bordereau extract.
The nightly batch picks up open nordic storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
