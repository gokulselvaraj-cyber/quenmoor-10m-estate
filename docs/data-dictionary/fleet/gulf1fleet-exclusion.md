# Gulf1Fleet Exclusion

Underwriting authority limits apply to the gulf1fleet exclusion; amounts above the limit go to a referral queue.
The gulf1fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Finance team.
