# Baltic Reinsurance Bordereau

Underwriting authority limits apply to the baltic reinsurance bordereau; amounts above the limit go to a referral queue.
The baltic reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
