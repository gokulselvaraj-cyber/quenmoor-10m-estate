# Inland Exposure

Underwriting authority limits apply to the inland exposure; amounts above the limit go to a referral queue.
The inland exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Finance team.
