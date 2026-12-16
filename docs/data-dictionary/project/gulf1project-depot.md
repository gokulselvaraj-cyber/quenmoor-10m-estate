# Gulf1Project Depot

The gulf1project depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1project depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
