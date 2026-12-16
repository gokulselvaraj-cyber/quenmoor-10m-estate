# Levant2Hull Commission

The levant2hull commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Finance team.
