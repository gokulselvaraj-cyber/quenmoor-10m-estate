# Baltic Broker Policy

Underwriting authority limits apply to the baltic broker policy; amounts above the limit go to a referral queue.
The baltic broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
