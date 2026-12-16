# Amer Storage Voyage

The amer storage voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer storage voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Underwriting team.
