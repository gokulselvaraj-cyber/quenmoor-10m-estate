# Levant2Broker Allocation

Underwriting authority limits apply to the levant2broker allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2broker allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
