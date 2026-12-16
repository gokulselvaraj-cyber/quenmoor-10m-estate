# Apac1Offshore Accumulation

The apac1offshore accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1offshore accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
