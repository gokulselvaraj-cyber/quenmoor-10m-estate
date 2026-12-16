# Emea1Transit Statement

The emea1transit statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1transit statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
