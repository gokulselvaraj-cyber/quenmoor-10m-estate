# Baltic Project Binder

Underwriting authority limits apply to the baltic project binder; amounts above the limit go to a referral queue.
The baltic project binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
