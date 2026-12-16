# Apac1Transit Certificate

The apac1transit certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1transit certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| country code | code | 2 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| cargo class | code | 4 |
| sum insured | dec | 15 |

Owner: Underwriting team.
