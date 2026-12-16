# Apac Liability Vessel

Underwriting authority limits apply to the apac liability vessel; amounts above the limit go to a referral queue.
The apac liability vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Reinsurance team.
