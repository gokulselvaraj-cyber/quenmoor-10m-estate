# Levant2Liability Claim

The nightly batch picks up open levant2liability claim records and carries them into the bordereau extract.
Finance reconciles the levant2liability claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Operations team.
