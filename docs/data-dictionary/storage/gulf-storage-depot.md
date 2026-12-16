# Gulf Storage Depot

The gulf storage depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf storage depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
