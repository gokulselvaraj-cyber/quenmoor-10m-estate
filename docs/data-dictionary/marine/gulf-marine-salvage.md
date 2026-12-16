# Gulf Marine Salvage

The gulf marine salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf marine salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| country code | code | 2 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Reinsurance team.
