# Emea1Cargo Warranty

The emea1cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1cargo warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Operations team.
