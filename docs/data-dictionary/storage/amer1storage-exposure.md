# Amer1Storage Exposure

The amer1storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
