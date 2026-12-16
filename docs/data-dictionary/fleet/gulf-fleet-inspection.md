# Gulf Fleet Inspection

Underwriting authority limits apply to the gulf fleet inspection; amounts above the limit go to a referral queue.
The gulf fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created by | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Reinsurance team.
