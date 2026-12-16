# Amer1Transit Recovery

The amer1transit recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1transit recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
