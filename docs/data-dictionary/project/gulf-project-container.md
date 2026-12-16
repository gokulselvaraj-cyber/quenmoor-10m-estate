# Gulf Project Container

The gulf project container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf project container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
