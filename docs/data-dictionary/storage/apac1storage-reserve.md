# Apac1Storage Reserve

The apac1storage reserve is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| quantity | int | 9 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
