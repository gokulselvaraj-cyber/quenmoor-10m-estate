# Levant Project Condition

Underwriting authority limits apply to the levant project condition; amounts above the limit go to a referral queue.
The nightly batch picks up open levant project condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| priority | int | 3 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
