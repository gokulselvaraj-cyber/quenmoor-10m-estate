# Levant Inland Treaty

The nightly batch picks up open levant inland treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant inland treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
