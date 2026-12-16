# Apac1Broker Commission

The apac1broker commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1broker commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| priority | int | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
