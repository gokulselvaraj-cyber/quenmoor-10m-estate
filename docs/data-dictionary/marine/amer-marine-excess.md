# Amer Marine Excess

Underwriting authority limits apply to the amer marine excess; amounts above the limit go to a referral queue.
The amer marine excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
