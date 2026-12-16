# Nordic1Fleet Binder

The nordic1fleet binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1fleet binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
