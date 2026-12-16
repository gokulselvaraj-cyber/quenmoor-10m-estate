# Baltic Broker Document

Underwriting authority limits apply to the baltic broker document; amounts above the limit go to a referral queue.
The baltic broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
