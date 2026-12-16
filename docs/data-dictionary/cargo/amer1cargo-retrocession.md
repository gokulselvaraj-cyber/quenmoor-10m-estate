# Amer1Cargo Retrocession

The amer1cargo retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1cargo retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
