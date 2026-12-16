# Gulf Broker Voyage

Underwriting authority limits apply to the gulf broker voyage; amounts above the limit go to a referral queue.
The gulf broker voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
