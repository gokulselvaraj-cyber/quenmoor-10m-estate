# Apac1Hull Currency

The apac1hull currency is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
