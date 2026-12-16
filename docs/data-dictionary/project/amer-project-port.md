# Amer Project Port

The amer project port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer project port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
