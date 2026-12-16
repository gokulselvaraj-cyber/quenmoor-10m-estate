# Amer Storage Vessel

Underwriting authority limits apply to the amer storage vessel; amounts above the limit go to a referral queue.
The amer storage vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
