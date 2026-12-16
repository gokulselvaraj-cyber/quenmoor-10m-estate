# Amer1Liability Deductible

The nightly batch picks up open amer1liability deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1liability deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Underwriting team.
