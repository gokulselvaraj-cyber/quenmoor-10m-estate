# Amer Project Hold

Underwriting authority limits apply to the amer project hold; amounts above the limit go to a referral queue.
The nightly batch picks up open amer project hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Underwriting team.
