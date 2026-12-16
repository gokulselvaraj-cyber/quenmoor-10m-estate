# Fleet Settlement

Underwriting authority limits apply to the fleet settlement; amounts above the limit go to a referral queue.
The fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| peril code | code | 4 |

Owner: Finance team.
