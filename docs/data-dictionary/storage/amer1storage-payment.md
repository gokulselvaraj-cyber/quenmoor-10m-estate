# Amer1Storage Payment

Underwriting authority limits apply to the amer1storage payment; amounts above the limit go to a referral queue.
The amer1storage payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
