# Apac Fleet Tariff

The apac fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac fleet tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| line count | int | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Claims team.
