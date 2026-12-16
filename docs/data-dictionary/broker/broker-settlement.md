# Broker Settlement

The broker settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the broker settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
